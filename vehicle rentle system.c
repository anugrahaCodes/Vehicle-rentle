#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>  // Added for atoi
#include <ctype.h>   // Added for tolower

#define RESET "\033[0m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN "\033[36m"
#define WHITE "\033[37m"

#define MAX_VEHICLES 100  // Maximum number of vehicles

struct Customer {
    char name[50];
    char email[50];
    char password[20];
    char phoneNo[15];
};

struct Vehicle {
    char type[10];  // "car", "bus", "bike" (lowercase)
    char name[50];
    int available;
    int price;  // Price per day
};

struct Vehicle vehicles[MAX_VEHICLES];
int vehicleCount = 0;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void printCarArt() {
    printf(CYAN "     ______\n");
    printf("    /|_||_\\`.__\n");
    printf("   (   _    _ _\\\n");
    printf("   =`-(_)--(_)-'\n" RESET);
}

void printBusArt() {
    printf(YELLOW "     __________\n");
    printf("    /          \\\n");
    printf("   |  BUS       |\n");
    printf("    \\__________/\n" RESET);
}

void printBikeArt() {
    printf(MAGENTA "     __o\n");
    printf("   _ \\<,_\n");
    printf("  (_)/ (_)\n" RESET);
}

void saveVehicles() {
    FILE *fp = fopen("vehicles.txt", "w");
    if (fp) {
        for (int i = 0; i < vehicleCount; i++) {
            fprintf(fp, "%s,%s,%d,%d\n", vehicles[i].type, vehicles[i].name, vehicles[i].available, vehicles[i].price);
        }
        fclose(fp);
    }
}

void loadVehicles() {
    FILE *fp = fopen("vehicles.txt", "r");
    vehicleCount = 0;
    if (fp) {
        char line[200];
        while (fgets(line, sizeof(line), fp) && vehicleCount < MAX_VEHICLES) {
            sscanf(line, "%[^,],%[^,],%d,%d", vehicles[vehicleCount].type, vehicles[vehicleCount].name, &vehicles[vehicleCount].available, &vehicles[vehicleCount].price);
            toLowerCase(vehicles[vehicleCount].type);  // Ensure lowercase
            vehicleCount++;
        }
        fclose(fp);
    }
    // If no file, add defaults
    if (vehicleCount == 0) {
        strcpy(vehicles[0].type, "car");
        strcpy(vehicles[0].name, "BMW");
        vehicles[0].available = 5;
        vehicles[0].price = 10400;
        strcpy(vehicles[1].type, "car");
        strcpy(vehicles[1].name, "Mercedes");
        vehicles[1].available = 4;
        vehicles[1].price = 11700;
        strcpy(vehicles[2].type, "bus");
        strcpy(vehicles[2].name, "Tata");
        vehicles[2].available = 3;
        vehicles[2].price = 15600;
        strcpy(vehicles[3].type, "bus");
        strcpy(vehicles[3].name, "Volvo");
        vehicles[3].available = 2;
        vehicles[3].price = 18200;
        strcpy(vehicles[4].type, "bike");
        strcpy(vehicles[4].name, "Kawasaki");
        vehicles[4].available = 10;
        vehicles[4].price = 5200;
        strcpy(vehicles[5].type, "bike");
        strcpy(vehicles[5].name, "Honda");
        vehicles[5].available = 8;
        vehicles[5].price = 4550;
        vehicleCount = 6;
        saveVehicles();
    }
}

struct Customer signUp() {  
    struct Customer cust;
    printf(GREEN "Customer Sign-Up\n" RESET);
    printf("Enter Name: ");
    scanf("%s", cust.name);
    printf("\n");
    printf("Enter Email: ");
    scanf("%s", cust.email);
    printf("\n");
    printf("Enter Password: ");
    scanf("%s", cust.password);
    printf("Enter Phone No: ");
    scanf("%s", cust.phoneNo);
    
    // Write to customers.txt
    FILE *fp = fopen("customers.txt", "a+");
    if (fp) {
        int count = 0;
        char line[200];
        while (fgets(line, sizeof(line), fp)) count++;
        fprintf(fp, "%d,%s,%s,%s\n", count + 1, cust.name, cust.email, cust.phoneNo);
        fclose(fp);
    }
    
    printf(GREEN "Sign-up complete!\n" RESET);
    return cust;
}

void adminLogin() {
    char username[20];
    char password[20];
    printf("Admin Login\n");
    printf("Enter Username: ");
    scanf("%s", username);
    printf("Enter Password: ");
    scanf("%s", password);
    
    if (strcmp(username, "admin") == 0 && strcmp(password, "admin") == 0) {
        printf(GREEN "Login successful!\n" RESET);
        int adminChoice;
        while (1) {
            printf("Admin Menu:\n");
            printf("1. View Vehicle Availability\n");
            printf("2. View Customer Records\n");
            printf("3. View Rental Records\n");
            printf("4. View Total Revenue\n");
            printf("5. Add Vehicle\n");
            printf("6. Logout\n");
            printf("Enter choice: ");
            scanf("%d", &adminChoice);
            
            if (adminChoice == 1) {
                printf("Vehicle Availability:\n");
                for (int i = 0; i < vehicleCount; i++) {
                    printf("%s: %s - Available: %d, Price: NPR %d per day\n", vehicles[i].type, vehicles[i].name, vehicles[i].available, vehicles[i].price);
                }
            } else if (adminChoice == 2) {
                FILE *fp = fopen("customers.txt", "r");
                if (fp) {
                    char line[200];
                    printf("Customer Records:\n");
                    while (fgets(line, sizeof(line), fp)) {
                        int num;
                        char name[50], email[50], phone[15];
                        sscanf(line, "%d,%[^,],%[^,],%s", &num, name, email, phone);
                        printf("%d. Name: %s, Email: %s, Phone: %s\n", num, name, email, phone);
                    }
                    fclose(fp);
                } else {
                    printf("No records found.\n");
                }
            } else if (adminChoice == 3) {
                FILE *fp = fopen("rentals.txt", "r");
                if (fp) {
                    char line[200];
                    printf("Rental Records:\n");
                    while (fgets(line, sizeof(line), fp)) {
                        int num, duration, cost;
                        char name[50], model[20], rented[20], ret[20];
                        sscanf(line, "%d,%[^,],%[^,],%[^,],%[^,],%d,%d", &num, name, model, rented, ret, &duration, &cost);
                        printf("%d. Customer: %s, Model: %s, Rented: %s, Return: %s, Duration: %d days, Cost: %d\n", num, name, model, rented, ret, duration, cost);
                    }
                    fclose(fp);
                } else {
                    printf("No records found.\n");
                }
            } else if (adminChoice == 4) {
                FILE *fp = fopen("rentals.txt", "r");
                int total = 0;
                if (fp) {
                    char line[200];
                    while (fgets(line, sizeof(line), fp)) {
                        char *token = strtok(line, ",");
                        for (int i = 0; i < 6; i++) token = strtok(NULL, ",");
                        if (token) total += atoi(token);
                    }
                    fclose(fp);
                }
                printf("Total Revenue: NPR %d\n", total);
            } else if (adminChoice == 5) {
                if (vehicleCount >= MAX_VEHICLES) {
                    printf(RED "Maximum vehicles reached.\n" RESET);
                    continue;
                }
                char type[10], name[50];
                int available, price;
                printf("Add Vehicle\n");
                printf("Enter Vehicle Type (Car, Bus, Bike): ");
                scanf("%s", type);
                toLowerCase(type);  // Convert to lowercase
                printf("Enter Vehicle Name: ");
                scanf("%s", name);
                printf("Enter Number of Available: ");
                scanf("%d", &available);
                printf("Enter Price per Day (NPR): ");
                scanf("%d", &price);
                strcpy(vehicles[vehicleCount].type, type);
                strcpy(vehicles[vehicleCount].name, name);
                vehicles[vehicleCount].available = available;
                vehicles[vehicleCount].price = price;
                vehicleCount++;
                saveVehicles();
                printf(GREEN "Vehicle added successfully!\n" RESET);
            } else if (adminChoice == 6) {
                printf("Logged out.\n");
                break;
            } else {
                printf(RED "Invalid choice.\n" RESET);
            }
        }
    } else {
        printf(RED "Invalid username or password.\n" RESET);
    }
}

void rentVehicle(struct Customer cust) {
    int vehicleTypeChoice;
    int modelChoice;
    int duration;
    int totalCost;
    char paymentMethod[20];
    char cardNumber[20];
    char pin[10];
    time_t now;
    struct tm *local;
    struct tm rentedDate;
    struct tm returnDate;
    
    printf(BLUE "\nWelcome, %s! Proceeding to Vehicle Rental.\n" RESET, cust.name);
    
    // Display types
    printf("Available Vehicle Types:\n");
    printf("1. Car\n");
    printCarArt();
    printf("2. Bus\n");
    printBusArt();
    printf("3. Bike\n");
    printBikeArt();
    printf("Enter your choice (1-3): ");
    scanf("%d", &vehicleTypeChoice);
    
    char selectedType[10];
    if (vehicleTypeChoice == 1) strcpy(selectedType, "car");
    else if (vehicleTypeChoice == 2) strcpy(selectedType, "bus");
    else if (vehicleTypeChoice == 3) strcpy(selectedType, "bike");
    else {
        printf(RED "Invalid choice.\n" RESET);
        return;
    }
    
    // Display models for the type
    printf(GREEN "%s Models:\n" RESET, selectedType);
    int count = 0;
    for (int i = 0; i < vehicleCount; i++) {
        if (strcmp(vehicles[i].type, selectedType) == 0) {
            count++;
            printf("%d. %s (Available: %d) - NPR %d per day\n", count, vehicles[i].name, vehicles[i].available, vehicles[i].price);
        }
    }
    if (count == 0) {
        printf(RED "No vehicles available for this type.\n" RESET);
        return;
    }
    printf("Enter model choice (1-%d): ", count);
    scanf("%d", &modelChoice);
    if (modelChoice < 1 || modelChoice > count) {
        printf(RED "Invalid choice.\n" RESET);
        return;
    }
    
    // Find the selected vehicle
    int selectedIndex = -1;
    count = 0;
    for (int i = 0; i < vehicleCount; i++) {
        if (strcmp(vehicles[i].type, selectedType) == 0) {
            count++;
            if (count == modelChoice) {
                selectedIndex = i;
                break;
            }
        }
    }
    
    if (vehicles[selectedIndex].available <= 0) {
        printf(RED "Sorry, %s is not available.\n" RESET, vehicles[selectedIndex].name);
        return;
    }
    
    printf(YELLOW "You selected %s.\n" RESET, vehicles[selectedIndex].name);
    
    printf("Enter rental duration (in days): ");
    scanf("%d", &duration);
    if (duration <= 0) {
        printf(RED "Invalid duration.\n" RESET);
        return;
    }
    
    time(&now);
    local = localtime(&now);
    rentedDate = *local;
    returnDate = *local;
    returnDate.tm_mday += duration;
    mktime(&returnDate);
    
    totalCost = vehicles[selectedIndex].price * duration;
    printf(CYAN "Total cost: NPR %d\n" RESET, totalCost);
    printf("Rented Date: %02d/%02d/%04d\n", rentedDate.tm_mday, rentedDate.tm_mon + 1, rentedDate.tm_year + 1900);
    printf("Return Date: %02d/%02d/%04d\n", returnDate.tm_mday, returnDate.tm_mon + 1, returnDate.tm_year + 1900);
    
    printf("Enter payment method (e.g., Credit Card, Cash): ");
    getchar(); 
    fgets(paymentMethod, sizeof(paymentMethod), stdin);
    paymentMethod[strcspn(paymentMethod, "\n")] = 0;  
    
    if (strcmp(paymentMethod, "Credit Card") == 0 || strcmp(paymentMethod, "credit card") == 0) {
        printf("Enter Card Number: ");
        scanf("%s", cardNumber);
        printf("Enter PIN: ");
        scanf("%s", pin);
        printf(GREEN "Card verified successfully!\n" RESET);
    }
    
    printf(GREEN "Payment of NPR %d via %s processed successfully!\n" RESET, totalCost, paymentMethod);
    
    // Write to rentals.txt
    char rentedStr[20], returnStr[20];
    sprintf(rentedStr, "%02d/%02d/%04d", rentedDate.tm_mday, rentedDate.tm_mon + 1, rentedDate.tm_year + 1900);
    sprintf(returnStr, "%02d/%02d/%04d", returnDate.tm_mday, returnDate.tm_mon + 1, returnDate.tm_year + 1900);
    FILE *fp = fopen("rentals.txt", "a+");
    if (fp) {
        int count = 0;
        char line[200];
        while (fgets(line, sizeof(line), fp)) count++;
        fprintf(fp, "%d,%s,%s,%s,%s,%d,%d\n", count + 1, cust.name, vehicles[selectedIndex].name, rentedStr, returnStr, duration, totalCost);
        fclose(fp);
    }
    
    vehicles[selectedIndex].available--;
    saveVehicles();
    printf(GREEN "Rental confirmed! %s rented for %d days. Remaining %s: %d\n" RESET, vehicles[selectedIndex].name, duration, vehicles[selectedIndex].name, vehicles[selectedIndex].available);
    printf("Returning to main menu...\n");
}

int main() {
    int choice;
    struct Customer newCust;
    loadVehicles();  // Load vehicles at start
    
    while (1) {  
        printf(GREEN"<------------- Vehicle Rental System------------>\n"RESET);
        printf("1. Customer Sign-Up\n");
        printf("2. Admin Login\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        if (choice == 1) {
            printf("Proceeding to Customer Sign-Up...\n");
            newCust = signUp();
            rentVehicle(newCust);
        } else if (choice == 2) {
            adminLogin();
        } else {
            printf(RED "Please choose it between the given choice.\n" RESET);
        }
    }
    
    return 0;
}

