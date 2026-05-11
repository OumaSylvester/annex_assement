#include <stdio.h>
#include <stdlib.h>


long pthFactor(long n, long p)
{
    struct factor{
        long factor;
        struct factor *next;        
    }factor;

    long count = 0;
    long pth_factor = 0;
    struct factor *head = NULL;
    struct factor *current = NULL;
    head = current;
    for(long i = 1; i <= n; i++){
        if(n % i == 0){
            current = (struct factor*)malloc(sizeof(struct factor));
            current->factor = i;
            current->next = NULL;
            current = current->next;
            count++;

            if(count == p){
                pth_factor = i;
                // i could have ended the loop here if all we wanted was the pth factor. Also instead of getting
                // all factors then looping throught them to get the pth factor, we could have just kept a count of the factors and returned/stored the pth one when we found it.
            }
        }
    }
    return pth_factor;
}

int main()
{
    long n = 1000000;
    long p = 1;
    long result = pthFactor(n, p);
    printf("The %ld-th factor of %ld is: %ld\n", p, n, result);
    return 0;
}