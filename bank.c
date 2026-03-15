#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct User{
    char username[15];
    char password[15];
    float balance;
    char trash[2];
}; typedef struct User user;

user bUser;

user verifyUsername(char username[]);
int verifyAccount();
int createAccount();
int printLoginMenu();
void printRegisterMenu();
void printLoggedMenu();
void updateFile(user fUser);
void checkBalance();
void withdrawal();
void deposit();
void transfer();

int main() {
    int opt;
    while(1) {
        system("cls");
        printf("1 - Login\n2 - Register\n3 - Quit\n> ");
        if (scanf("%d", &opt) != 1) break;

        if (opt == 1) {
            if (printLoginMenu() == 0) { 
                printf("HERE");
                printLoggedMenu();      
            }
        } else if (opt == 2) {
            printRegisterMenu();
        } else {
            exit(0);
        }
    }
    return 0;
}

int printLoginMenu(){
    system("cls");
    memset(&bUser, 0, sizeof(user));
    printf("-----Login-----\n");
    printf("Username: ");
    scanf("%14s", &bUser.username);
    printf("Password: ");
    scanf("%14s", &bUser.password);
    return verifyAccount();
}

void printRegisterMenu(){
    system("cls");
    memset(&bUser, 0, sizeof(user)); 
    printf("------Register-------\n");
    printf("Username: ");
    scanf("%14s", bUser.username); 
    printf("Password: ");
    scanf("%14s", bUser.password);
    
    int r = createAccount();
    if(r == 0){
        bUser.balance = 0; 
        printf("Account created successfully");
        sleep(1);
    }else{
        fprintf(stderr, "Error on account creation");
        sleep(1);
        printRegisterMenu();
    }
}

int verifyAccount() {
    FILE *f = fopen("accounts.txt", "rb");
    if (f == NULL) {
        printf("No accounts found. Please register first.\n");
        return 1;
    }

    user tempUser;
    int found = 0;

    while (fread(&tempUser, sizeof(user), 1, f) == 1) {
        if (strcmp(bUser.username, tempUser.username) == 0 && 
            strcmp(bUser.password, tempUser.password) == 0) {
            bUser = tempUser;
            found = 1;
            break;
        }
    }

    fclose(f);

    if (found) {
        printf("\nLogin Successful!\n");
        sleep(2);
        return 0;
    } else {
        printf("\nInvalid username or password.\n");
        sleep(2);
        return 1;
    }
}

void printLoggedMenu() {
    int opt = 0;
    while (opt != 5) {
        system("cls");
        printf("---- Welcome, %s ----\n", bUser.username);
        printf("1 - Check Balance\n2 - Withdrawal\n3 - Deposit\n4 - Transfer\n5 - Logout\n> ");
        scanf("%d", &opt);

        if(opt == 1) checkBalance();
        else if(opt == 2) withdrawal();
        else if(opt == 3) deposit();
        else if(opt == 4) transfer();
        else if(opt == 5) return;
    }
}

void updateFile(user fUser) {
    FILE *f = fopen("accounts.txt", "rb+"); 
    if (f == NULL) return;

    user temp;
    while (fread(&temp, sizeof(user), 1, f)) {
        if (strcmp(temp.username, fUser.username) == 0) {
            fseek(f, -sizeof(user), SEEK_CUR);
            fwrite(&fUser, sizeof(user), 1, f);
            break;
        }
    }
    fclose(f);
}

void checkBalance(){
    system("cls");
    printf("Your current balance is: %.2f", bUser.balance);
    sleep(2);
}

void withdrawal(){
    float quant;
    system("cls");
    printf("How much do wou want to withdrawal: ");
    scanf("%f", &quant);
    if(quant > 0 && quant <= bUser.balance){
        bUser.balance -= quant;
        updateFile(bUser);
        printf("Successful -%.2f. Your current balance is: %.2f", quant, bUser.balance);
    }else{
        fprintf(stderr, "It wasn't possible to do this operation");
    }
    sleep(2);
}

void deposit(){
    float quant;
    system("cls");
    printf("How much do you want to deposit: ");
    scanf("%f", &quant);
    if(quant > 0){
        bUser.balance += quant;
        updateFile(bUser);
        printf("Successful -%.2f. Your current balance is: %.2f", quant, bUser.balance);
    }else{
        fprintf(stderr, "It wasn't possible to do this operation.");
    }
}

void transfer(){
    char ans[15];
    user transferUser;
    float value;
    system("cls");
    printf("Type a username to transfer to or 'back' to back to menu: ");
    scanf("%14s", ans);
    transferUser = verifyUsername(ans);
    if(strcmp(ans, bUser.username)== 0){
        printf("You can't transfer to yourself.\n");
        sleep(1);
        return;
    }

    if(strcmp(ans, "back") == 0){
        return;
    }else if(transferUser.username[0] != '\0'){
        printf("Type the value that you wanna transfer: ");
        scanf("%f", &value);
        if(value > 0 && value <= bUser.balance){
            bUser.balance -= value;
            transferUser.balance += value;
            updateFile(bUser);
            updateFile(transferUser);
            printf("Successfully transferred the amount of %.2f. Current balance: %.2f", value, bUser.balance);
        }else{
            fprintf(stderr, "It wasn't possible to do this operation.");
        }
    }else{
        fprintf(stderr, "User not found");
    }
    sleep(2);
}

int createAccount(){
    FILE *f;
    f = fopen("accounts.txt", "ab");
    if(f == NULL){
        return 1;
    }
    if(strcmp(verifyUsername(bUser.username).username, bUser.username) == 0){
        fprintf(stderr, "Username already exists.\n");
        sleep(2);
        return 1;
    }
    fwrite(&bUser, sizeof(user), 1, f);
    rewind(f);
    fclose(f);
    return 0;
}

user verifyUsername(char username[]){
    FILE *f;
    user tempUser;
    memset(&tempUser, 0, sizeof(user)); 
    int qtd;
    f = fopen("accounts.txt", "rb");
    qtd = fread(&tempUser, sizeof(user), 1, f);
    while (qtd > 0){
        if(strcmp(username, tempUser.username) == 0){
            fclose(f);
            return tempUser;
        }
        qtd = fread(&tempUser, sizeof(user), 1, f);
    }

    fclose(f);
    memset(&tempUser, 0, sizeof(user));
    return tempUser;
}