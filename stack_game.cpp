#include<iostream>
#include<vector>
using namespace std;

// ===== COLORS =====
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"

// ===== STACK =====
vector<int> arr(5,0);
int top = -1, cheak = 1;

// ===== UTILS =====
bool isPowertwo(int n){
    return n > 0 && (n & (n - 1)) == 0;
}

string getColor(int value) {
    switch (value) {
         case 2: return GREEN;
        case 4: return CYAN;
        case 8: return BLUE;
        case 16: return YELLOW;
        case 32: return MAGENTA;
        case 64: return RED;
        case 128: return GREEN;
        case 256: return CYAN;
        case 512: return BLUE;
        case 1024: return YELLOW;
        case 2048: return MAGENTA;
        case 4096: return RED;
        case 8192: return GREEN;
        case 16384: return CYAN;
        case 32768: return BLUE;
        case 65536: return YELLOW;
        case 131072: return MAGENTA;
        default: return RESET;
    }
}
void clearScreen(){
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}
void display(){
    clearScreen();
    cout << CYAN << "==== STACK MERGE GAME ====" << RESET << endl;

    for (int i = 4; i >= 0; i--){
        cout << "| ";
        if (i <= top)
            cout << getColor(arr[i]) << arr[i] << RESET;
        else
            cout << "   ";
        cout << " |" << endl;
    }
    cout << "=========================" << endl;
}
void push(int value){
    if (value <= 1 || !isPowertwo(value)){
        cout << "Invalid number! Enter power of 2 (>=2)\n";
        return;
    }
    if (top < 4){
        arr[++top] = value;
    } else {
        top++;
        arr[top] = value;
    }

    for (int i = top; i >= 1; i--){
        if (arr[i] == arr[i - 1]){
            arr[i - 1] *= 2;
            for (int j = i; j < top; j++){
                arr[j] = arr[j + 1];
            }
            top--; 
            i++; 
        }
    }
    if (top >= 5){
        cout << "\033[31mGAME OVER!\033[0m" << endl;
        cheak = 0;
        display();
        return;
    }

    display();
}
int main(){
    cout << CYAN << "Welcome to Stack Merge Game" << RESET << endl;
    int value;

    while (cheak){
        display();
        cout << "Enter power of 2 (0 to exit): ";
        cin >> value;

        if (value == 0) break;
        push(value);
    }

    cout << GREEN << "Thanks for playing!" << RESET << endl;
    return 0;
}
