#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Customer
{
    int id;
    char name[50];
    char phone[20];
};

void login();
void addCustomer();
void viewCustomers();
void searchCustomer();
void updateCustomer();
void deleteCustomer();

void login()
{
    char username[20];
    char password[20];
    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);
    if(strcmp(username,"admin")==0 &&
    strcmp(password,"1234")==0)
    {
     printf("\nLogin Successful!\n");
    }
    else
    {
     printf("\nInvalid Username or Password!\n");
     exit(0);
    }
}
void addCustomer()
{
    FILE *fp;
    struct Customer c;

    fp = fopen("customer.txt","a");

    printf("\nEnter Customer ID: ");
    scanf("%d",&c.id);

    printf("Enter Name: ");
    scanf("%s",c.name);

    printf("Enter Phone: ");
    scanf("%s",c.phone);

    fprintf(fp,"%d %s %s\n", c.id, c.name,c.phone);

    fclose(fp);

    printf("\nCustomer Added Successfully!\n");
}
void viewCustomers()
{
    FILE *fp;
    struct Customer c;

    fp = fopen("customer.txt","r");

    if(fp == NULL)
    {
        printf("\nNo Customer Found!\n");
        return;
    }

    printf("\nID\tNAME\tPHONE\n");
    printf("--------------------------------\n");

    while(fscanf(fp,"%d %s %s",&c.id, c.name,c.phone) != EOF)
    {
        printf("%d\t%s\t%s\n", c.id, c.name,c.phone);
    }

    fclose(fp);
}
void searchCustomer()
{
    FILE *fp;
    struct Customer c;
    int searchID;
    int found = 0;

    printf("\nEnter Customer ID: ");
    scanf("%d",&searchID);

    fp = fopen("customer.txt","r");

    if(fp == NULL)
    {
        printf("\nFile Not Found!\n");
        return;
    }

    while(fscanf(fp,"%d %s %s", &c.id, c.name, c.phone)!=EOF)
    {
        if(c.id == searchID)
        {
            printf("\nCustomer Found\n");
            printf("ID    : %d\n",c.id);
            printf("Name  : %s\n",c.name);
            printf("Phone : %s\n",c.phone);
            found = 1;
            break;
        }
    }

    fclose(fp);
    if(found == 0)
    {
        printf("\nCustomer Not Found!\n");
    }
}
void updateCustomer()
{
    FILE *fp,*temp;
    struct Customer c;
    int id;
    int found = 0;
    printf("\nEnter Customer ID to Update: ");
    scanf("%d",&id);
    fp = fopen("customer.txt","r");
    temp = fopen("temp.txt","w");
    while(fscanf(fp,"%d %s %s", &c.id, c.name,c.phone)!=EOF)
    {
        if(c.id == id)
        {
            found = 1;
            printf("New Name: ");
            scanf("%s",c.name);
            printf("New Phone: ");
            scanf("%s",c.phone);
        }

        fprintf(temp,"%d %s %s\n", c.id, c.name, c.phone);
    }
    fclose(fp);
    fclose(temp);
    remove("customer.txt");
    rename("temp.txt","customer.txt");
    if(found)
     printf("\nCustomer Updated Successfully!\n");
    else
     printf("\nCustomer Not Found!\n");
}
void deleteCustomer()
{
    FILE *fp,*temp;
    struct Customer c;
    int id;
    int found = 0;
    printf("\nEnter Customer ID to Delete: ");
    scanf("%d",&id);
    fp = fopen("customer.txt","r");
    temp = fopen("temp.txt","w");
    while(fscanf(fp,"%d %s %s",&c.id, c.name, c.phone)!=EOF)
    {
        if(c.id == id)
        {
            found = 1;
        }
        else
        {
            fprintf(temp,"%d %s %s\n", c.id, c.name,c.phone);
        }
    }
    fclose(fp);
    fclose(temp);
    remove("customer.txt");
    rename("temp.txt","customer.txt");
    if(found)
        printf("\nCustomer Deleted Successfully!\n");
    else
        printf("\nCustomer Not Found!\n");
}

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

    login();

    while(1)
    {
        printf("\n===== HOTEL RESERVATION AND MANAGEMENT SYSTEM =====\n");
        printf("\n1. Add Customer");
        printf("\n2. View Customer");
        printf("\n3. Search Customer");
        printf("\n4. Update Customer");
        printf("\n5. Delete Customer");
        printf("\n6. Generate Bill");
        printf("\n7. Record Payment");
        printf("\n8. Payment History");
        printf("\n9. Booking History");
        printf("\n10. Customer Report");
        printf("\n11. Income Report");
        printf("\n12. Show All Reports");
        printf("\n13. Exit");

        printf("\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                addCustomer();
                break;

            case 2:
                viewCustomers();
                break;

            case 3:
                searchCustomer();
                break;

            case 4:
                updateCustomer();
                break;

            case 5:
                deleteCustomer();
                break;

            case 6:
                generateBill();
                break;

            case 7:
                recordPayment();
                break;

            case 8:
                paymentHistory();
                break;

            case 9:
                bookingHistory();
                break;

            case 10:
                customerReport();
                break;

            case 11:
                incomeReport();
                break;

            case 12:
                showReport();
                break;

            case 13:
                exit(0);

            default:
                printf("\nInvalid Choice!\n");
        }
    }

    return 0;
}
