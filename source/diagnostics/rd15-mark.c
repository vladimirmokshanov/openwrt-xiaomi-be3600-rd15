/* RD15 trial-only, also included by PID 1. No subprocess, network or flash device I/O. */
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>
#include <sys/stat.h>
#include <time.h>
#include <stdbool.h>
#include <sys/types.h>
#define RDLOG ".rd15-early-current"
#define RDPREV ".rd15-early-previous"

static bool rd_match(const char *path, const char *want)
{
    char line[96] = "";
    FILE *f = fopen(path, "r");
    if (!f) return false;
    if (!fgets(line, sizeof(line), f)) line[0] = 0;
    fclose(f);
    line[strcspn(line, "\n")] = 0;
    return !strcmp(line, want);
}
static int rd_append(const char *dir, const char *line, bool rotate, bool carry)
{
    int fd = -1, rc = -1, d;
    struct stat st;
    d = open(dir, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
    if (d < 0) return -1;
    if (rotate && renameat(d,RDLOG,d,RDPREV) < 0 && errno != ENOENT) goto done;
    fd = openat(d,RDLOG,O_WRONLY|O_APPEND|O_CREAT|O_NOFOLLOW|O_NONBLOCK|O_CLOEXEC,0600);
    if (fd < 0 || fstat(fd,&st) || !S_ISREG(st.st_mode) || st.st_uid != geteuid() ||
        st.st_nlink != 1 || (st.st_mode & 077) || st.st_size > 32768) goto done;
    if (carry) {
        char b[2048];
        int src = open("/tmp/" RDLOG, O_RDONLY|O_NOFOLLOW|O_CLOEXEC|O_NONBLOCK);
        if (src >= 0) {
            ssize_t n = 0;
            if (!fstat(src,&st) && S_ISREG(st.st_mode) && st.st_uid == geteuid() &&
                st.st_nlink == 1 && !(st.st_mode & 077))
                n = read(src,b,sizeof(b));
            close(src);
            if (n > 0 && write(fd,b,n) != n) goto done;
        }
    }
    if (write(fd,line,strlen(line)) != (ssize_t)strlen(line)) goto done;
    if (!strcmp(dir,"/overlay") && (fsync(fd) || fsync(d))) goto done;
    rc=0;
done:
    if (fd>=0) close(fd);
    close(d);
    return rc;
}
static void rd_write_at(const char *stage, struct timespec now)
{
    int keep = errno;
    bool persistent=false, ram=false;
    char line[512],source[128],mnt[128],fs[32],opts[128],id[40]="unknown";
    FILE *fp=fopen("/proc/mounts","r");
    if (fp) {
        while (fgets(line,sizeof(line),fp)) {
            if (sscanf(line,"%127s %127s %31s %127s",source,mnt,fs,opts)!=4) continue;
            bool rw=!strcmp(opts,"rw") || !strncmp(opts,"rw,",3);
            if (!strcmp(mnt,"/tmp")) ram=rw && !strcmp(fs,"tmpfs");
            if (!strcmp(mnt,"/overlay"))
                persistent=rw && !strcmp(fs,"ubifs") &&
                    (!strcmp(source,"/dev/ubi0_2") || !strcmp(source,"ubi0_2") ||
                     !strcmp(source,"ubi0:rootfs_data"));
        }
        fclose(fp);
    }
    persistent=persistent && rd_match("/sys/class/ubi/ubi0/mtd_num","19") &&
        rd_match("/sys/class/ubi/ubi0_2/name","rootfs_data");
    bool begin=!strcmp(stage,"80-enter");
    bool mount=!strncmp(stage,"80-mounted-",11);
    if (begin || mount) {
        fp=fopen("/proc/sys/kernel/random/boot_id","r");
        if (fp) {
            if (!fgets(id,sizeof(id),fp)) strcpy(id,"unknown");
            fclose(fp);
        }
        id[strcspn(id,"\n")]=0;
    } else id[0]=0;
    snprintf(line,sizeof(line),"%ld.%09ld %.160s%s%s storage=%s\n",
        (long)now.tv_sec, now.tv_nsec, stage, id[0]?" boot_id=":"",id,persistent?"ubi19":"ram");
    int k=open("/dev/kmsg",O_WRONLY|O_NONBLOCK|O_CLOEXEC|O_NOFOLLOW);
    if (k>=0) {
        dprintf(k,"<5>rd15: %s",line);
        close(k);
    }
    if (!persistent || rd_append("/overlay",line,mount,mount && ram)<0) {
        if (ram) {
            if (persistent) {
                char *s = strstr(line,"storage=ubi19");
                if (s) strcpy(s,"store=failed\n");
            }
            rd_append("/tmp",line,begin,false);
        }
    }
    errno=keep;
}
#ifndef RD_STANDALONE
#include <dirent.h>
#include <stdlib.h>
#include <signal.h>
/* Called once per transition. The uloop parent owns signal dispositions and reaping.
 * Only the child performs file I/O. It cannot keep the watchdog or ubus alive. */
static void rd_mark(const char *stage)
{
    int keep = errno;
    struct timespec now={0};
    clock_gettime(CLOCK_MONOTONIC,&now);
    if (fork()==0) {
        sigset_t mask;
        sigfillset(&mask);
        sigprocmask(SIG_SETMASK,&mask,NULL);
        DIR *d=opendir("/proc/self/fd");
        if (!d) _exit(0);
        struct dirent *entry;
        while ((entry=readdir(d))) {
            if (entry->d_name[0]=='.') continue;
            int fd=atoi(entry->d_name);
            if (fd!=dirfd(d)) close(fd);
        }
        closedir(d);
        rd_write_at(stage,now);
        _exit(0);
    }
    errno=keep;
}
#else
int main(int argc, char **argv)
{
    struct timespec now={0};
    clock_gettime(CLOCK_MONOTONIC,&now);
    if (argc==2) rd_write_at(argv[1],now);
    return 0;
}
#endif
