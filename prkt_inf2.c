#include <stdio.h>
#define MEMORY_SIZE 65536
#define DATA_SIZE (256 * 1024)
#define MAX_N 100000

char memory[MEMORY_SIZE];

void print_digit(long long n) {
    if (n / 10 != 0) print_digit(n / 10);
    putchar((int)(n % 10) + '0');
}

void print_encrypted(long long n, int key) {
    int digits[20], count = 0;
    if (n == 0) digits[count++] = 0;
    while (n > 0) {
        digits[count++] = (int)(n % 10);
        n /= 10;
    }
    for (int i = count - 1; i >= 0; i--)
        putchar(((digits[i] + key) % 10) + '0');
}

int main(void) {
    long long sum = 0;
    volatile char data[DATA_SIZE];
    char cpu_model[64];
    int model_len = 0;

    setbuf(stdin, NULL);
    int ch = getchar();

    while (ch != EOF && ch != ' ' && ch != '\n' &&
           ch != '\t' && ch != '\r') {
        if (model_len < (int)sizeof(cpu_model) - 1)
            cpu_model[model_len++] = (char)ch;
        ch = getchar();
    }
    cpu_model[model_len] = '\0';

    if (model_len == 0) {
        puts("Ошибка: модель процессора не задана.");
        return 1;
    }

    while (ch == ' ' || ch == '\n' || ch == '\t' || ch == '\r')
        ch = getchar();

    int N = 0, has_digit = 0;
    while (ch >= '0' && ch <= '9') {
        has_digit = 1;
        if (N > MAX_N / 10 ||
            (N == MAX_N / 10 && ch - '0' > MAX_N % 10)) {
            puts("Ошибка: N должно быть не больше 100000.");
            return 1;
        }
        N = N * 10 + (ch - '0');
        ch = getchar();
    }
    if (!has_digit) {
        puts("Ошибка: число N не введено.");
        return 1;
    }

    for (int i = 1; i <= N; i++) {
        sum += i;
        memory[i % MEMORY_SIZE] = (char)(i % 256);
        data[i % DATA_SIZE] = (char)((sum + i) % 256);
    }

    int key = (unsigned char)cpu_model[0];

    puts("CPU model:");
    for (int i = 0; cpu_model[i] != '\0'; i++)
        putchar(cpu_model[i]);
    putchar('\n');

    puts("Sum:");
    print_digit(sum);
    putchar('\n');

    puts("Encrypted sum:");
    print_encrypted(sum, key);
    putchar('\n');
    return 0;
}
