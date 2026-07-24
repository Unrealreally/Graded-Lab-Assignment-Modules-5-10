#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

struct Employee {
    int id;
    char name[20];
    float salary;
};

int main()
{
    int fd;
    
    struct Employee emp1 = {1, "Alice", 50000};
    struct Employee emp2 = {2, "Bob", 60000};

    fd = open("employees.dat", O_CREAT | O_RDWR, 0644);

    if(fd < 0)
    {
        perror("File open failed");
        exit(1);
    }

    write(fd, &emp1, sizeof(emp1));
    write(fd, &emp2, sizeof(emp2));

    printf("Employee records written.\n");


    // Update second employee record
    lseek(fd, sizeof(emp1), SEEK_SET);

    struct Employee update = {2, "Bob", 75000};

    write(fd, &update, sizeof(update));

    printf("Employee record updated.\n");


    // Read records
    lseek(fd, 0, SEEK_SET);

    struct Employee read_emp;

    printf("\nEmployee Records:\n");

    while(read(fd, &read_emp, sizeof(read_emp)))
    {
        printf("ID: %d Name: %s Salary: %.2f\n",
        read_emp.id,
        read_emp.name,
        read_emp.salary);
    }


    close(fd);

    return 0;
}