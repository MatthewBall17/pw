#include <stdio.h>
#include <ctype.h>

#define MEM_SIZE 65536
#define DATA_SIZE (256 * 1024) // 256 КБ
#define L1_SIZE (64 * 1024) // 64 КБ
#define MAX_N 100000
#define MAX_LEN 20 // максимальная длина модели процессора

#if DATA_SIZE <= L1_SIZE
#error "Объем данных меньше L1!"
#endif

static volatile char memory[MEM_SIZE];
static volatile char data[DATA_SIZE];

void print_sum_and_encrypted(long long sum, char *cpu_model, int model_len) {
    // обычная сумма
    char reverse_digits[20];
    int num_len = 0;
    while(sum > 0) {
        reverse_digits[num_len++] = sum % 10 + '0';
        sum /= 10;
    }
    char digits[20];
    for(int i = 0; i < num_len; i++) {
        digits[i] = reverse_digits[num_len - (i+1)];
        putchar(digits[i]);
    }
    putchar('\n');
    // зашифрованная сумма
    for(int i = 0; i < num_len; i++) {
        int digit = digits[i] - '0';
        int encrypted_digit = (int)(cpu_model[i % model_len] + digit) % 10;
        putchar(encrypted_digit + '0');
    }
    putchar('\n');
}
int main(void) {
    // уровень "отлично"
    setbuf(stdin, NULL);
    // читаем модель CPU
    char cpu_model[MAX_LEN];
    int c, model_len = 0;
    while((c = getchar()) != EOF && isgraph(c)) {
        if(model_len < MAX_LEN - 1) cpu_model[model_len++] = c;
    }
    cpu_model[model_len] = '\0';
    if(model_len == 0) return 1;
    // читаем число N
    int N = 0;
    int read_N = 0; // проверка чтения N
    while((c = getchar()) != EOF) {
        if (isdigit(c)) {
            N = N*10 + (int)(c - '0');
            read_N = 1;
            if(N > MAX_N) {
                N = MAX_N; break;
            }
        }
        else if(read_N) break;
    }
    if(N == 0) return 1;
    // вычислительная нагрузка на CPU и RAM
    long long sum = 0;
    for(int i = 1; i <= N; i++) {
        sum += i;
        memory[i % MEM_SIZE] = i % 256;
        data[i % DATA_SIZE] = (sum + i) % 256;
    }
    // вывод обычной суммы и зашифрованной
    print_sum_and_encrypted(sum, cpu_model, model_len);
    return 0;
}