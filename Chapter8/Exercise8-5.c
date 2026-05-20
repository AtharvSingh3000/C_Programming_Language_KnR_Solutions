#include <stdio.h>
#include <sys/stat.h>
#include <dirent.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <pwd.h>
#include <grp.h>

void print_mode(mode_t mode)
{
    printf("%c", S_ISDIR(mode) ? 'd' : S_ISLNK(mode) ? 'l' : '-');
    printf("%c%c%c", (mode&S_IRUSR)?'r':'-', (mode&S_IWUSR)?'w':'-', (mode&S_IXUSR)?'x':'-');
    printf("%c%c%c", (mode&S_IRGRP)?'r':'-', (mode&S_IWGRP)?'w':'-', (mode&S_IXGRP)?'x':'-');
    printf("%c%c%c", (mode&S_IROTH)?'r':'-', (mode&S_IWOTH)?'w':'-', (mode&S_IXOTH)?'x':'-');
}

void fsize(const char *name)
{
    struct stat st;
    if (lstat(name, &st) < 0) {
        perror(name); return;
    }

    print_mode(st.st_mode);
    printf(" %3lu", (unsigned long)st.st_nlink);

    struct passwd *pw = getpwuid(st.st_uid);
    struct group  *gr = getgrgid(st.st_gid);
    printf(" %-8s %-8s", pw ? pw->pw_name : "?", gr ? gr->gr_name : "?");
    printf(" %8lld", (long long)st.st_size);

    char timebuf[64];
    struct tm *tm = localtime(&st.st_mtime);
    strftime(timebuf, sizeof(timebuf), "%b %e %H:%M", tm);
    printf(" %s %s\n", timebuf, name);

    /* Recurse into directories */
    if (S_ISDIR(st.st_mode)) {
        DIR *dp = opendir(name);
        struct dirent *ep;
        char path[1000];
        if (dp) {
            while ((ep = readdir(dp)) != NULL) {
                if (strcmp(ep->d_name,".")==0 || strcmp(ep->d_name,"..")==0) continue;
                snprintf(path, sizeof(path), "%s/%s", name, ep->d_name);
                fsize(path);
            }
            closedir(dp);
        }
    }
}

int main(int argc, char *argv[])
{
    if (argc == 1) fsize(".");
    else while (--argc > 0) fsize(*++argv);
    return 0;
}
