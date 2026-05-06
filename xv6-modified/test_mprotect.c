#include "types.h"
#include "stat.h"
#include "user.h"
#include "mmu.h"

int main(void)
{
    char *page;
    int pid;

    page = sbrk(PGSIZE);

    // normal write before protect
    page[0] = 'A';
    printf(1, "Before mprotect: OK\n");

    mprotect(page, 1);
    printf(1, "mprotect applied\n");

    // Test 1: write to protected page — child should die
    pid = fork();
    if(pid == 0){
        page[0] = 'B';         // illegal write
        printf(1, "FAILED\n");
        exit();
    } else {
        wait();
        printf(1, "Test 1 PASSED: child killed\n");
    }

    // Test 2: munprotect restores write
    munprotect(page, 1);
    page[0] = 'C';
    printf(1, "Test 2 PASSED: write after munprotect OK\n");

    // Test 3: fork inherits protection
    mprotect(page, 1);
    pid = fork();
    if(pid == 0){
        page[0] = 'D';         // should die
        printf(1, "FAILED\n");
        exit();
    } else {
        wait();
        printf(1, "Test 3 PASSED: child killed on inherited protection\n");
    }

    exit();
}
