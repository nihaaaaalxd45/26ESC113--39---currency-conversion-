
#include <stdio.h>
#include <string.h>

#define MAX_RECORDS 100
#define CURRENCY_COUNT 6

typedef struct {
    char code[4];
    char name[20];
    double rate;
} Currency;

typedef struct {
    int serialNo;
    double inrAmount;
    int currencyIndex;
    double convertedAmount;
} Conversion;

Currency currencies[CURRENCY_COUNT] = {
    {"USD", "US Dollar", 0.0120},
    {"EUR", "Euro", 0.0110},
    {"GBP", "British Pound", 0.0095},
    {"AED", "UAE Dirham", 0.0440},
    {"SAR", "Saudi Riyal", 0.0450},
    {"JPY", "Japanese Yen", 1.8200}
};

Conversion history[MAX_RECORDS];
int historyCount = 0;

void showMenu(void);
void convertCurrency(void);
void reverseConversion(void);
void showRateTable(void);
void updateRate(void);
void showHistory(void);

int main(void) {
    int choice;

    do {
        showMenu();
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            return 1;
        }

        switch (choice) {
            case 1:
                convertCurrency();
                break;

            case 2:
                reverseConversion();
                break;

            case 3:
                showRateTable();
                break;

            case 4:
                updateRate();
                break;

            case 5:
                showHistory();
                break;

            case 6:
                printf("\nThank you for using Currency Converter!\n");
                break;

            default:
                printf("\nInvalid choice. Select 1 to 6.\n");
        }

    } while (choice != 6);

    return 0;
}

void showMenu(void) {
    printf("\n====================================\n");
    printf("       CURRENCY CONVERTER\n");
    printf("====================================\n");
    printf("1. Convert INR to foreign currency\n");
    printf("2. Convert foreign currency to INR (F1)\n");
    printf("3. View exchange rate table\n");
    printf("4. Update exchange rate (F2)\n");
    printf("5. View conversion history\n");
    printf("6. Exit\n");
    printf("====================================\n");
}

void convertCurrency(void) {
    double amount, result;
    int i, choice;

    if (historyCount >= MAX_RECORDS) {
        printf("History is full.\n");
        return;
    }

    printf("\nEnter amount in INR: ");
    if (scanf("%lf", &amount) != 1 || amount <= 0) {
        printf("Invalid amount.\n");
        return;
    }

    printf("\nChoose target currency:\n");

    for (i = 0; i < CURRENCY_COUNT; i++) {
        printf("%d. %s (%s)\n", i + 1,
               currencies[i].name, currencies[i].code);
    }

    printf("Enter choice: ");

    if (scanf("%d", &choice) != 1 ||
        choice < 1 || choice > CURRENCY_COUNT) {
        printf("Invalid choice.\n");
        return;
    }

    i = choice - 1;
    result = amount * currencies[i].rate;

    history[historyCount].serialNo = historyCount + 1;
    history[historyCount].inrAmount = amount;
    history[historyCount].currencyIndex = i;
    history[historyCount].convertedAmount = result;
    historyCount++;

    printf("\nConversion successful!\n");
    printf("%.2f INR = %.4f %s\n",
           amount, result, currencies[i].code);
}

void reverseConversion(void) {
    double amount, result;
    int i, choice;

    if (historyCount >= MAX_RECORDS) {
        printf("History is full.\n");
        return;
    }

    printf("\nChoose foreign currency:\n");

    for (i = 0; i < CURRENCY_COUNT; i++) {
        printf("%d. %s (%s)\n", i + 1,
               currencies[i].name, currencies[i].code);
    }

    printf("Enter choice: ");

    if (scanf("%d", &choice) != 1 ||
        choice < 1 || choice > CURRENCY_COUNT) {
        printf("Invalid choice.\n");
        return;
    }

    i = choice - 1;

    printf("Enter foreign currency amount: ");

    if (scanf("%lf", &amount) != 1 || amount <= 0) {
        printf("Invalid amount.\n");
        return;
    }

    result = amount / currencies[i].rate;

    history[historyCount].serialNo = historyCount + 1;
    history[historyCount].inrAmount = result;
    history[historyCount].currencyIndex = i;
    history[historyCount].convertedAmount = amount;
    historyCount++;

    printf("\nReverse conversion successful!\n");
    printf("%.4f %s = %.2f INR\n",
           amount, currencies[i].code, result);
}

void showRateTable(void) {
    int i;

    printf("\nEXCHANGE RATE TABLE\n");
    printf("------------------------------------------\n");
    printf("%-5s %-20s %s\n",
           "Code", "Currency", "Rate");

    for (i = 0; i < CURRENCY_COUNT; i++) {
        printf("%-5s %-20s %.4f\n",
               currencies[i].code,
               currencies[i].name,
               currencies[i].rate);
    }

    printf("------------------------------------------\n");
    printf("Rate represents foreign currency per 1 INR.\n");
}

void updateRate(void) {
    int i, choice;
    double newRate;

    showRateTable();

    printf("\nSelect currency to update (1-%d): ",
           CURRENCY_COUNT);

    if (scanf("%d", &choice) != 1 ||
        choice < 1 || choice > CURRENCY_COUNT) {
        printf("Invalid currency choice.\n");
        return;
    }

    printf("Enter new exchange rate for %s: ",
           currencies[choice - 1].code);

    if (scanf("%lf", &newRate) != 1 || newRate <= 0) {
        printf("Invalid exchange rate.\n");
        return;
    }

    i = choice - 1;
    currencies[i].rate = newRate;

    printf("\nExchange rate updated successfully!\n");
    printf("%s new rate = %.4f\n",
           currencies[i].code, currencies[i].rate);
}

void showHistory(void) {
    int i, index;

    if (historyCount == 0) {
        printf("\nNo conversions made yet.\n");
        return;
    }

    printf("\nCONVERSION HISTORY\n");
    printf("----------------------------------------------------------\n");

    printf("%-6s %-15s %-12s %-15s\n",
           "S.No.", "INR Amount", "Currency", "Converted");

    for (i = 0; i < historyCount; i++) {
        index = history[i].currencyIndex;

        printf("%-6d %-15.2f %-12s %-15.4f\n",
               history[i].serialNo,
               history[i].inrAmount,
               currencies[index].code,
               history[i].convertedAmount);
    }

    printf("----------------------------------------------------------\n");
}
