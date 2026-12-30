#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#define NOMINMAX
#include <windows.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

void mean(void)
{
    FILE *f = fopen("temp.txt", "r");
    double x, s = 0;
    int n = 0;
    if (!f) {
        puts("Нет temp.txt. Создайте его в работе 19");
        return;
    }
    while (fscanf(f,"%lf",&x) == 1) {
        if (isfinite(x) && trunc(x) == x) {
            s += x;
            n++;
        }
    }
    fclose(f);
    if (n) printf("Среднее целых чисел = %g\n", s/n);
    else puts("Целых чисел нет");
}

double change(double x, int n, int k)
{
    switch (k) {
    case 1: if (n%2 == 0) return 0; break;
    case 2: if (x > 100) return x/2; break;
    case 3: if (x > 0) return x/4; break;
    case 4: return round(x*0.3);
    case 5: return x-1000;
    case 7: return x+n;
    case 8: if (n%3 == 0) return 2*x; break;
    case 9: if (n%4 == 0) return x/2; break;
    case 10: return ceil(1.66*x);
    case 11: return x*x;
    }
    return x;
}

int convert(char *name, int k)
{
    const char *suffix[] = {"","even0","half100","quarter","round","minus1000",
        "mean","index","triple","fourth","ceil","square","sign"};
    char out[280];
    char *dot = strrchr(name,'.');
    if (!dot || dot == name || strchr(dot,'/') || strchr(dot,'\\')) dot = name+strlen(name);
    sprintf(out,"%.*s%s%s",(int)(dot-name),name,suffix[k],dot);
    FILE *f = fopen(name,"r");
    if (!f) return 0;
    FILE *g = fopen(out,"w");
    if (!g) {
        fclose(f);
        return 0;
    }
    int n = 0;
    double x, prev = 0;
    while (fscanf(f,"%lf",&x) == 1 && isfinite(x)) {
        n++;
        if (k == 6) {
            if (n > 1) fprintf(g,"%.15g\n",prev/2+x/2);
            prev = x;
        }
        else if (k == 12) {
            if (x > 0) fputs("положит\n",g);
            else if (x < 0) fputs("отриц\n",g);
            else fputs("ноль\n",g);
        }
        else fprintf(g,"%.15g\n",change(x,n,k));
    }
    int ok = feof(f) && n > (k == 6) && !ferror(g);
    fclose(f);
    if (fclose(g)) ok = 0;
    if (ok) printf("Результат: %s\n",out);
    return ok;
}

int word(unsigned char c)
{
    return isalnum(c) || c == '_' || c == '\'' || c >= 128;
}

int winter(void)
{
    char s[512], name[256];
    int n = 0;
    printf("Вариант 23. Удаление каждого второго слова из winter.txt. Имя нового файла: ");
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
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    char name[256];
    int k;
    mean();
    puts("Файл чисел, например temp.txt:");
    if (scanf(" %255[^\n]",name) != 1) return 1;
    puts("1. Обнулить каждое второе    2. Делить числа > 100 на 2");
    puts("3. Положительные делить на 4   4. Округлить 0.3x");
    puts("5. Вычесть 1000    6. Средние соседних пар");
    puts("7. Прибавить номер    8. Удвоить каждое третье");
    puts("9. Делить каждое четвёртое на 2    10. Округлить 1.66x вверх");
    puts("11. Квадраты    12. Знаки чисел    0. Перейти к заданию 23");
    while (1) {
        printf("Операция: ");
        if (scanf("%d",&k) != 1) return 1;
        if (!k || k == 23) break;
        if (k < 1 || k > 12) puts("Неверный номер");
        else if (!convert(name,k)) puts("Проверьте файл и количество чисел");
    }
    if (winter()) {
        puts("Проверьте winter.txt и выберите свободное имя");
        return 1;
    }
    puts("Текст сохранён");
    return 0;
}
