// Implement a miniature query engine that supports sequential scan, filter, and projection using iterator-style design.
#include<stdio.h>
#include<string.h>

#define MAX_STUDENTS 5

struct Student
{
    char name[50];
    int age;
    char city[50];
};

struct Student students[MAX_STUDENTS] = 
{
    {"Alex",19,"New York"},
    {"Aamon",13,"Mexico"},
    {"Joy",21,"Chicago"},
    {"Yin",18,"Mosccow"},
    {"Yu Zhong",20,"Manali"}
};

int table_size = 5;
int current_index = 0;

void table_scan_open()
{
    current_index = 0;
    printf("Table Scan opened.\n");
}

struct Student* table_scan_next()
{
    if(current_index >= table_size)
    {
        return NULL;
    }
    return &students[current_index++];
}

void table_scan_close()
{
    current_index = 0;
    printf("TableScan closed.\n");
}

struct Student *current_row = NULL;

void filter_open()
{
    printf("Filter Opened for (age > 20).\n");
    table_scan_open();
}

struct Student* filter_next()
{
    while((current_row = table_scan_next()) != NULL)
    {
        if(current_row->age > 20)
        {
            return current_row;
        }
    }
    return NULL;
}

void filter_close()
{
    table_scan_close();
    printf("Filter Closed.\n");
}

void projection_open()
{
    printf("Projection opened.\n");
    filter_open();
}

void projection_next()
{
    struct Student *row;
    while((row = filter_next()) != NULL)
    {
        printf("\nResult -> Name: %s Age: %d\n\n", row->name, row->age);
    }
}

void projection_close()
{
    filter_close();
    printf("Projection closed.\n");
}

int main()
{
    projection_open();
    projection_next();
    projection_close();
    return 0;
}
