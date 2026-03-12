#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *next;
};

struct node *head = NULL;
struct node *tail = NULL;

void display()
{
    struct node *temp;

    if (head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    temp = head;
    do
    {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != head);

    printf("(head)\n");
}

void insertBegin(int value)
{
    struct node *temp = (struct node*)malloc(sizeof(struct node));
    temp->data = value;

    if (head == NULL)
    {
        head = tail = temp;
        temp->next = head;
    }
    else
    {
        temp->next = head;
        head = temp;
        tail->next = head;
    }
}


void insertEnd(int value)
{
    struct node *temp = (struct node*)malloc(sizeof(struct node));
    temp->data = value;

    if (head == NULL)
    {
        head = tail = temp;
        temp->next = head;
    }
    else
    {
        tail->next = temp;
        tail = temp;
        tail->next = head;
    }
}

void insertPosition(int value, int pos)
{
    struct node *temp, *current;
    int i = 1;

    if (pos == 1)
    {
        insertBegin(value);
        return;
    }

    temp = (struct node*)malloc(sizeof(struct node));
    temp->data = value;

    current = head;

    while (i < pos - 1 && current->next != head)
    {
        current = current->next;
        i++;
    }

    temp->next = current->next;
    current->next = temp;

    if (current == tail)
        tail = temp;
}

void deleteBegin()
{
    struct node *temp;

    if (head == NULL)
    {
        printf("List empty\n");
        return;
    }

    if (head == tail)
    {
        free(head);
        head = tail = NULL;
    }
    else
    {
        temp = head;
        head = head->next;
        tail->next = head;
        free(temp);
    }
}


void deleteEnd()
{
    struct node *temp, *current;

    if (head == NULL)
    {
        printf("List empty\n");
        return;
    }

    if (head == tail)
    {
        free(head);
        head = tail = NULL;
    }
    else
    {
        current = head;

        while (current->next != tail)
            current = current->next;

        temp = tail;
        tail = current;
        tail->next = head;

        free(temp);
    }
}


void deletePosition(int pos)
{
    struct node *temp, *current;
    int i = 1;

    if (pos == 1)
    {
        deleteBegin();
        return;
    }

    current = head;

    while (i < pos - 1 && current->next != head)
    {
        current = current->next;
        i++;
    }

    temp = current->next;
    current->next = temp->next;

    if (temp == tail)
        tail = current;

    free(temp);
}

int main()
{
    int choice, value, pos;

    while (1)
    {
        printf("\n1.Insert Begin");
        printf("\n2.Insert End");
        printf("\n3.Insert Position");
        printf("\n4.Delete Begin");
        printf("\n5.Delete End");
        printf("\n6.Delete Position");
        printf("\n7.Display");
        printf("\n8.Exit");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                insertBegin(value);
                break;

            case 2:
                printf("Enter value: ");
                scanf("%d", &value);
                insertEnd(value);
                break;

            case 3:
                printf("Enter value and position: ");
                scanf("%d %d", &value, &pos);
                insertPosition(value, pos);
                break;

            case 4:
                deleteBegin();
                break;

            case 5:
                deleteEnd();
                break;

            case 6:
                printf("Enter position: ");
                scanf("%d", &pos);
                deletePosition(pos);
                break;

            case 7:
                display();
                break;

            case 8:
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}
