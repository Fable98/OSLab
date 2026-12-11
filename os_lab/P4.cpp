
#include <stdio.h>
#include <stdlib.h>

int mutex = 1, empty = 3, full = 0, x = 0;

int wait_sem(int s) { return (--s); }
int signal_sem(int s) { return (++s); }

void producer()
{
    mutex = wait_sem(mutex);
    full = signal_sem(full);
    empty = wait_sem(empty);
    x++;
    printf("\nproducer produces the item %d", x);
    if (x == 3)
        printf("\n Items in buffer are :%d%d%d", x - 2, x - 1, x);
    mutex = signal_sem(mutex);
}

void consumer()
{
    mutex = wait_sem(mutex);
    full = wait_sem(full);
    empty = signal_sem(empty);
    printf("\nConsumer consumes item %d", x);
    x--;
    mutex = signal_sem(mutex);
    printf("\nRemaining items in the buffer is:%d%d", x - 1, x);
}

int main()
{
    int n;
    printf("\n1.producer 2:Consumer 3.Exit\n");
    while (1)
    {
        printf("\nEnter your choice:");
        if (scanf("%d", &n) != 1) break;
        switch (n)
        {
        case 1:
            if ((mutex == 1) && (empty != 0))
                producer();
            else
                printf("Buffer is full\n");
            break;
        case 2:
            if ((mutex == 1) && (full != 0))
                consumer();
            else
                printf("Buffer is empty\n");
            break;
        case 3:
            exit(0);
        }
    }
    return 0;
}
