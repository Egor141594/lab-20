#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

void mean(void)
{
    FILE *f = fopen("temp.txt", "r");
    double x, s = 0;
    int n = 0;
    if (!f) {
        puts("Run lab19 to create temp.txt");
        return;
    }
    while (fscanf(f,"%lf",&x) == 1) {
        if (isfinite(x) && trunc(x) == x) {
            s += x;
            n++;
        }
    }
    fclose(f);
    if (n) printf("Mean of integers = %g\n", s/n);
    else puts("No integers");
}

int diff(void)
{
    char name[256], out[280], *dot, *slash;
    double x;
    printf("Input file: ");
    if (scanf(" %255[^\n]",name) != 1) return 1;
    FILE *f = fopen(name,"r");
    if (!f) return 1;
    strcpy(out,name);
    dot = strrchr(out,'.');
    slash = strrchr(out,'\\');
    if (!dot || (slash && slash > dot) || strchr(dot,'/')) strcat(out,"minus1000");
    else {
        int i = (int)(dot-out);
        strcpy(dot,"minus1000");
        strcat(out,name+i);
    }
    FILE *g = fopen(out,"w");
    if (!g) {
        fclose(f);
        return 1;
    }
    while (fscanf(f,"%lf",&x) == 1) fprintf(g,"%.15g\n",x-1000);
    int ok = feof(f);
    fclose(f);
    fclose(g);
    if (ok) puts(out);
    return !ok;
}

int word(unsigned char c)
{
    return isalnum(c) || c == '_' || c == '\'' || c >= 128;
}

int winter(void)
{
    char s[512], name[256];
    int n = 0;
    printf("New file for winter.txt: ");
    if (scanf(" %255[^\n]",name) != 1) return 1;
    FILE *f = fopen("winter.txt","r");
    if (!f) return 1;
    FILE *g = fopen(name,"wx");
    if (!g) {
        fclose(f);
        return 1;
    }
    while (fgets(s,sizeof s,f)) {
        int i = 0, printed = 0;
        while (s[i]) {
            if (!word(s[i])) {
                i++;
                continue;
            }
            n++;
            if (n%2 && printed) fputc(' ',g);
            while (word(s[i])) {
                if (n%2) fputc(s[i],g);
                i++;
            }
            if (n%2) printed++;
        }
        int len = (int)strlen(s);
        while (len && isspace((unsigned char)s[len-1])) len--;
        if (printed && len && strchr(".!?",s[len-1])) fputc(s[len-1],g);
        fputc('\n',g);
    }
    fclose(f);
    fclose(g);
    return 0;
}

int main(void)
{
    mean();
    if (diff()) puts("Check input file");
    if (winter()) {
        puts("Check winter.txt and choose an unused output name");
        return 1;
    }
    return 0;
}
