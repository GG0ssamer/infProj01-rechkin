#include <stdio.h>
#define MEM_SIZE 256

void print_state(int pc, int cmd, int operand);

int memory[MEM_SIZE];

// 0: pc, 1: acc, 2: ir, 3: int_vec, 4: halt, 5: err, 6: res1, 7: res2
int cpu_state[8]; 

int main(void){
    int i = 0;

    printf("чтение программы из sdtin...\n");   // перенаправление ввода (~ ❯ ./infProj01 < i.txt)
    while (i < MEM_SIZE && scanf("%d", &memory[i]) == 1) i++;
    
    cpu_state[0] = 1;             // pc начинается с 1 (0 - вектор прерываний)
    cpu_state[1] = 0;             // acc = 0
    cpu_state[2] = 0;             // ir = 0
    cpu_state[3] = memory[0];     // вектор прерываний = memory[0]
    cpu_state[4] = 0;             // флаг остановки (0 = работает)
    cpu_state[5] = 0;             // код ошибки

    int prog_size = i;
    if (prog_size == 0){
        printf("ошибка: программа не содержит данных.\n");
        return 1;
    }

    printf("содержимое памяти после загрузки:\n");
    for (int j = 0; j < prog_size; j++) printf("memory[%d]=%d\n", j, memory[j]);
    
    printf("инициализация cpu_state:\n");
    printf("cpu_state[0]=%d ; pc начинается с 1\n", cpu_state[0]);
    printf("cpu_state[1]=%d ; acc = 0\n", cpu_state[1]);
    printf("cpu_state[3]=%d ; вектор прерываний = %d\n", cpu_state[3], cpu_state[3]);
    printf("вывод программы:\n");

    while (!cpu_state[4]){
        int pc = cpu_state[0];

        if (pc < 0 || pc >= MEM_SIZE){
            cpu_state[5] = 1;               // ошибка: выход за границы
            printf("pc=%d: ОШИБКА: выход за границы памятм\n", pc);
            cpu_state[0] = cpu_state[3];    // переход на вектор прерываний
            cpu_state[4] = 1;               // остановка
            break;
        }

        int cmd = memory[pc];
        cpu_state[2] = cmd; // загрузка в регистр команд (ir)

        int operand = 0;    // команды 1, 2, 3 требуют операнда
        if (cmd == 1 || cmd == 2 || cmd == 3){
            if (pc + 1 >= MEM_SIZE){
                cpu_state[5] = 1;
                printf("pc=%d: ОШИБКА: операнд вне памяти\n", pc);
                cpu_state[0] = cpu_state[3];
                cpu_state[4] = 1;
                break;
            }
            operand = memory[pc + 1];
        }

        switch (cmd){
            case 0: // HALT
                print_state(pc, cmd, operand);
                cpu_state[4] = 1;
                break;
            case 1: // LOAD
                if (operand < 0 || operand >= MEM_SIZE){
                    cpu_state[5] = 2;
                    printf("pc=%d: команда 1ё, operand=%d, ОШИБКА: выход за границы\n", pc, operand);
                    cpu_state[0] = cpu_state[3];
                    cpu_state[4] = 1;
                    break;
                }
                cpu_state[1] = memory[operand];
                print_state(pc, cmd, operand);
                cpu_state[0] += 2;
                break;
            case 2: // MULT (Умножение)
                if (operand < 0 || operand >= MEM_SIZE){
                    cpu_state[5] = 2;
                    printf("pc=%d: команда 2, operand=%d, ОШИБКА: выход за границы\n", pc, operand);
                    cpu_state[0] = cpu_state[3];
                    cpu_state[4] = 1;
                    break;
                }
                cpu_state[1] = cpu_state[1] * memory[operand];
                print_state(pc, cmd, operand);
                cpu_state[0] += 2;
                break;
            case 3: // DIV (Деление)
                if (operand < 0 || operand >= MEM_SIZE){
                    cpu_state[5] = 2;
                    printf("pc=%d: команда 3, operand=%d, ОШИБКА: выход за границы\n", pc, operand);
                    cpu_state[0] = cpu_state[3];
                    cpu_state[4] = 1;
                    break;
                }
                if (memory[operand] == 0){
                    cpu_state[5] = 3;               // Код ошибки: деление на ноль
                    printf("pc=%d: команда 3, operand=%d, ОШИБКА: деление на 0\n", pc, operand);
                    cpu_state[0] = cpu_state[3];    // переход на вектор прерываний
                    cpu_state[4] = 1;               // остановка процессора
                    break;
                }
                cpu_state[1] = cpu_state[1] / memory[operand];
                print_state(pc, cmd, operand);
                cpu_state[0] += 2;
                break;
            default:
                printf("pc=%d: ОШИБКА: неизвестная команда %d\n", pc, cmd);
                cpu_state[4] = 1;
                break;
        }
    }

    if (cpu_state[5] != 0) printf("программа завершена с ошибкой (код %d)!\n", cpu_state[5]);
    else printf("программа успешно завершена!\n");
    return 0;
}

void print_state(int pc, int cmd, int operand){
    printf("pc=%d: команда %d, operand=%d, acc=%d\n",
        pc, cmd, operand, cpu_state[1]);
}
