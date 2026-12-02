#include <stdio.h>
#define MEM_SIZE 65536  // размер кольцевого массива
#define DATA_SIZE (256 * 1024)
#define L1_KB 32

char memory[MEM_SIZE];  // глобальный массив
char data[DATA_SIZE];

int main(void){
    long i, N = 0;  // число N, которое вводит пользователь и счётчик цикла
    int c, count = 0, j;
    long long sum = 0;
    char d[20];

    if (DATA_SIZE <= L1_KB * 1024) return 1;

    setbuf(stdin, NULL);
    c = getchar();

    while (c >= '0' && c <= '9'){
        N = N * 10 + (c - '0'); // сдвиг числа на разряд и + цифра
        c = getchar();          // чтение нового символ
    }                           // выход из цикла по '\n', пробелу или EOF

    for (i = 1; i <= N; i++){   // основной цикл нагрузки от 1 до N
        sum += i;
        memory[i % MEM_SIZE] = i % 256;
        data[i % DATA_SIZE] = (sum + i) % 256;
    }

    do{
        d[count] = sum % 10 + '0';  // последняя цифра суммы -> символ
        count++;                    // переход к следующей ячейке буфера
        sum /= 10;                  // отброс последней цифры
    } while (sum > 0);              // повтор, пока в сумме остались цифры

    for (j = count - 1; j >= 0; j--) putchar(d[j]);    // вывод цифры символом
    return 0;
}