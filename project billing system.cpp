

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GST_RATE 0.18

struct Product
{
    int code;
    char name[50];
    int quantity;
    float price;
    float total;
};

struct Bill
{
    int billNo;
    char customerName[50];
    int itemCount;
    struct Product items[50];
    float subtotal;
    float gst;
    float grandTotal;
};

/* Function Prototypes */
int generateBillNo();
void createBill();
void viewBills();
void searchBill();
int isDuplicateCode(struct Product items[], int count, int code);

int main()
{
    int choice;

    while (1)
    {
        printf("\n====================================");
        printf("\n        BILLING SYSTEM");
        printf("\n====================================");
        printf("\n1. Create New Bill");
        printf("\n2. View All Bills");
        printf("\n3. Search Bill");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            createBill();
            break;

        case 2:
            viewBills();
            break;

        case 3:
            searchBill();
            break;

        case 4:
            printf("\nThank You!\n");
            exit(0);

        default:
            printf("\nInvalid Choice!\n");
        }
    }

    return 0;
}

/* Generate Bill Number Automatically */
int generateBillNo()
{
    FILE *fp;
    int billNo = 1000;

    fp = fopen("billno.txt", "r");

    if (fp == NULL)
    {
        fp = fopen("billno.txt", "w");
        fprintf(fp, "%d", billNo);
        fclose(fp);
        return billNo;
    }

    fscanf(fp, "%d", &billNo);
    fclose(fp);

    billNo++;

    fp = fopen("billno.txt", "w");
    fprintf(fp, "%d", billNo);
    fclose(fp);

    return billNo;
}

/* Check Duplicate Product Code */
int isDuplicateCode(struct Product items[], int count, int code)
{
    int i;

    for (i = 0; i < count; i++)
    {
        if (items[i].code == code)
        {
            return 1;
        }
    }

    return 0;
}

/* Create New Bill */
void createBill()
{
    struct Bill bill;
    FILE *fp;
    int i;

    bill.billNo = generateBillNo();

    printf("\nEnter Customer Name: ");
    scanf(" %[^\n]", bill.customerName);

    printf("Enter Number of Products: ");
    scanf("%d", &bill.itemCount);

    while (bill.itemCount <= 0)
    {
        printf("Invalid! Enter again: ");
        scanf("%d", &bill.itemCount);
    }

    bill.subtotal = 0;

    for (i = 0; i < bill.itemCount; i++)
    {
        printf("\n--- Product %d ---\n", i + 1);

        /* Product Code */
        while (1)
        {
            printf("Enter Product Code: ");
            scanf("%d", &bill.items[i].code);

            if (isDuplicateCode(bill.items, i, bill.items[i].code))
            {
                printf("Duplicate Product Code! Enter Again.\n");
            }
            else
            {
                break;
            }
        }

        /* Product Name */
        printf("Enter Product Name: ");
        scanf(" %[^\n]", bill.items[i].name);

        while (strlen(bill.items[i].name) == 0)
        {
            printf("Name cannot be empty!\n");
            scanf(" %[^\n]", bill.items[i].name);
        }

        /* Quantity */
        printf("Enter Quantity: ");
        scanf("%d", &bill.items[i].quantity);

        while (bill.items[i].quantity <= 0)
        {
            printf("Quantity must be positive! Enter Again: ");
            scanf("%d", &bill.items[i].quantity);
        }

        /* Price */
        printf("Enter Unit Price: ");
        scanf("%f", &bill.items[i].price);

        while (bill.items[i].price <= 0)
        {
            printf("Price must be positive! Enter Again: ");
            scanf("%f", &bill.items[i].price);
        }

        bill.items[i].total =
            bill.items[i].quantity * bill.items[i].price;

        bill.subtotal += bill.items[i].total;
    }

    bill.gst = bill.subtotal * GST_RATE;
    bill.grandTotal = bill.subtotal + bill.gst;

    /* Print Bill */
    printf("\n====================================");
    printf("\n           FINAL BILL");
    printf("\n====================================");

    printf("\nBill No      : %d", bill.billNo);
    printf("\nCustomer Name: %s", bill.customerName);

    printf("\n\n-----------------------------------------------------------");
    printf("\nCode\tName\tQty\tPrice\tTotal");
    printf("\n-----------------------------------------------------------");

    for (i = 0; i < bill.itemCount; i++)
    {
        printf("\n%d\t%s\t%d\t%.2f\t%.2f",
               bill.items[i].code,
               bill.items[i].name,
               bill.items[i].quantity,
               bill.items[i].price,
               bill.items[i].total);
    }

    printf("\n-----------------------------------------------------------");
    printf("\nSubtotal : %.2f", bill.subtotal);
    printf("\nGST (18%%): %.2f", bill.gst);
    printf("\nGrand Total: %.2f", bill.grandTotal);
    printf("\n-----------------------------------------------------------\n");

    /* Save Bill */
    fp = fopen("bills.txt", "a");

    if (fp == NULL)
    {
        printf("\nFile Error!\n");
        return;
    }

    fprintf(fp, "\n====================================\n");
    fprintf(fp, "Bill No: %d\n", bill.billNo);
    fprintf(fp, "Customer Name: %s\n", bill.customerName);

    for (i = 0; i < bill.itemCount; i++)
    {
        fprintf(fp,
                "Code:%d Name:%s Qty:%d Price:%.2f Total:%.2f\n",
                bill.items[i].code,
                bill.items[i].name,
                bill.items[i].quantity,
                bill.items[i].price,
                bill.items[i].total);
    }

    fprintf(fp, "Subtotal: %.2f\n", bill.subtotal);
    fprintf(fp, "GST: %.2f\n", bill.gst);
    fprintf(fp, "Grand Total: %.2f\n", bill.grandTotal);

    fclose(fp);

    printf("\nBill Saved Successfully!\n");
}

/* View All Bills */
void viewBills()
{
    FILE *fp;
    char ch;

    fp = fopen("bills.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo Bills Found!\n");
        return;
    }

    printf("\n========== ALL BILLS ==========\n\n");

    while ((ch = fgetc(fp)) != EOF)
    {
        printf("%c", ch);
    }

    fclose(fp);
}

/* Search Bill */
void searchBill()
{
    FILE *fp;
    char line[200];
    int billNo, found = 0;

    printf("\nEnter Bill Number to Search: ");
    scanf("%d", &billNo);

    fp = fopen("bills.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo Bills Found!\n");
        return;
    }

    while (fgets(line, sizeof(line), fp))
    {
        if (strstr(line, "Bill No:"))
        {
            int storedBillNo;

            sscanf(line, "Bill No: %d", &storedBillNo);

            if (storedBillNo == billNo)
            {
                found = 1;

                printf("\n========== BILL FOUND ==========\n");
                printf("%s", line);

                while (fgets(line, sizeof(line), fp))
                {
                    if (strstr(line, "===================================="))
                        break;

                    printf("%s", line);
                }

                break;
            }
        }
    }

    if (!found)
    {
        printf("\nBill Not Found!\n");
    }

    fclose(fp);
}
