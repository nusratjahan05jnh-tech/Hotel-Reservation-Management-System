#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Booking
{
    int bookingID;
    int customerID;
    int roomNumber;
    int days;
    float roomPrice;
    float totalBill;
    char status[20];
};

struct Payment
{
    int paymentID;
    int bookingID;
    int customerID;
    float amount;
    char method[20];
};

void generateBill();
void recordPayment();
void paymentHistory();
void bookingHistory();
void customerReport();
void incomeReport();
void showReport();

void generateBill()

{
    FILE *fp, *bill;
    struct Booking b;
    int id, found = 0;

    printf("\nEnter Booking ID: ");
    scanf("%d", &id);

    fp = fopen("booking.txt", "r");

    if(fp == NULL)
    {
        printf("\nBooking File Not Found!\n");
        return;
    }

    while(fscanf(fp,"%d %d %d %d %f %f %s",
    &b.bookingID, &b.customerID,
    &b.roomNumber, &b.days,
    &b.roomPrice, &b.totalBill, b.status) == 7)
    {
        if(b.bookingID == id)
        {
            found = 1;

            printf("\n===== HOTEL BILL =====\n");
            printf("Booking ID : %d\n", b.bookingID);
            printf("Customer ID: %d\n", b.customerID);
            printf("Room Number: %d\n", b.roomNumber);
            printf("Total Days : %d\n", b.days);
            printf("Room Price : %.2f\n", b.roomPrice);

            b.totalBill = b.days * b.roomPrice;

            printf("\n");
            printf("Total Bill : %.2f Taka\n",
            b.totalBill);

            bill = fopen("bill.txt", "a");

            if(bill != NULL)
            {
                fprintf(bill,"%d %d %d %.2f\n",
                b.bookingID, b.customerID,
                b.roomNumber, b.totalBill);

                fclose(bill);
            }

            break;
        }
    }

    fclose(fp);

    if(found == 0)
    {
        printf("\nBooking Not Found!\n");
    }
}

void recordPayment()

{
    FILE *fp;
    struct Payment p;

    fp = fopen("payment.txt", "a");

    if(fp == NULL)
    {
        printf("\nFile Cannot Be Opened!\n");
        return;
    }

    printf("\nEnter Payment ID: ");
    scanf("%d", &p.paymentID);

    printf("Enter Booking ID: ");
    scanf("%d", &p.bookingID);

    printf("Enter Customer ID: ");
    scanf("%d", &p.customerID);

    printf("Enter Payment Amount: ");
    scanf("%f", &p.amount);

    printf("Enter Payment Method: ");
    scanf("%19s", p.method);

    fprintf(fp,"%d %d %d %.2f %s\n",
    p.paymentID, p.bookingID,
    p.customerID, p.amount, p.method);

    fclose(fp);

    printf("\nPayment Recorded Successfully!\n");
}

void paymentHistory()

{
    FILE *fp;
    struct Payment p;

    fp = fopen("payment.txt", "r");

    if(fp == NULL)
    {
        printf("\nNo Payment Record Found!\n");
        return;
    }

    printf("\n===== PAYMENT HISTORY =====\n");
    printf("ID\tBooking\tCustomer\tAmount\tMethod\n");

    while(fscanf(fp,"%d %d %d %f %19s",
    &p.paymentID, &p.bookingID,
    &p.customerID, &p.amount,
    p.method) == 5)
    {
        printf("%d\t%d\t%d\t\t%.2f\t%s\n",
        p.paymentID, p.bookingID,
        p.customerID, p.amount,
        p.method);
    }

    fclose(fp);

}

void bookingHistory()

{
    FILE *fp;
    struct Booking b;

    fp = fopen("booking.txt", "r");

    if(fp == NULL)
    {
        printf("\nNo Booking Record Found!\n");
        return;
    }

    printf("\n===== BOOKING HISTORY =====\n");
    printf("BookingID CustomerID Room Days Bill Status\n");

    while(fscanf(fp,"%d %d %d %d %f %f %19s",
    &b.bookingID, &b.customerID,
    &b.roomNumber, &b.days,
    &b.roomPrice, &b.totalBill,
    b.status) == 7)
    {
        printf("%d\t%d\t%d\t%d\t%.2f\t%s\n",
        b.bookingID, b.customerID,
        b.roomNumber, b.days,
        b.totalBill, b.status);
    }

    fclose(fp);
}


void customerReport()

{
    FILE *fp;
    int id, count = 0;
    char name[50], phone[20];

    fp = fopen("customer.txt", "r");

    if(fp == NULL)
    {
        printf("\nCustomer File Not Found!\n");
        return;
    }

    printf("\n===== CUSTOMER REPORT =====\n");
    printf("ID\tNAME\tPHONE\n");

    while(fscanf(fp,"%d %49s %19s",
    &id, name, phone) == 3)
    {
        printf("%d\t%s\t%s\n", id, name, phone);
        count++;
    }

    printf("\nTotal Customers: %d\n", count);

    fclose(fp);
}


void incomeReport()

{
    FILE *fp;
    struct Payment p;
    float totalIncome = 0;

    fp = fopen("payment.txt", "r");

    if(fp == NULL)
    {
        printf("\nPayment File Not Found!\n");
        return;
    }

    while(fscanf(fp,"%d %d %d %f %19s",
    &p.paymentID, &p.bookingID,
    &p.customerID, &p.amount,
    p.method) == 5)
    {
        totalIncome += p.amount;
    }

    printf("\n===== INCOME REPORT =====\n");
    printf("Total Recorded Income: %.2f Taka\n",
    totalIncome);

    fclose(fp);
}

void showReport()

{
    int choice;

    while(1)
    {
        printf("\n===== REPORT MENU =====\n");
        printf("\n1. Payment History");
        printf("\n2. Booking History");
        printf("\n3. Customer Report");
        printf("\n4. Income Report");
        printf("\n5. Back to Main Menu");
        printf("\nEnter Choice: ");

        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                paymentHistory();
                break;

            case 2:
                bookingHistory();
                break;

            case 3:
                customerReport();
                break;

            case 4:
                incomeReport();
                break;

            case 5:
                return;

            default:
                printf("\nInvalid Choice!\n");
        }
    }
}


int main()

{
    int choice;

    while(1)
    {
        printf("\n===== MEMBER 3 MENU =====\n");
        printf("\n1. Generate Bill");
        printf("\n2. Record Payment");
        printf("\n3. Payment History");
        printf("\n4. Booking History");
        printf("\n5. Customer Report");
        printf("\n6. Income Report");
        printf("\n7. Show All Reports");
        printf("\n8. Exit");

        printf("\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                generateBill();
                break;

            case 2:
                recordPayment();
                break;

            case 3:
                paymentHistory();
                break;

            case 4:
                bookingHistory();
                break;

            case 5:
                customerReport();
                break;

            case 6:
                incomeReport();
                break;

            case 7:
                showReport();
                break;

            case 8:
                exit(0);

            default:
                printf("\nInvalid Choice!\n");
        }
    }

    return 0;
}
