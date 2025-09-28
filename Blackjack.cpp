#include <cstdlib>
#include <iostream>
#include <ctime>
#include <cmath>
#include <string>

std::string cards = "223344556677889900jjqqkkaa223344556677889900jjqqkkaa";
const int handSize = 5;

int initialDrawLogic(char playerHand[]);
char cardDrawLogic(char playerHand[]);
int playerCardLogic (char playerHand[]);
char machineLogic (char machineHand[]);
void victoryLogic (int &playerHandValue, int &machineHandValue, int totalVictories[], char playerHand[], char machineHand[]);


int main () {
    srand (time(nullptr));

    char playerHand [] = {'n', 'n', 'n', 'n', 'n', 'n'};
    int playerHandValue {};

    char machineHand [] = {'n', 'n', 'n', 'n', 'n', 'n'};
    int machineHandValue {};

    int controlLogic {};

    int totalVictories [3] {0, 0, 0};//totalVictories index 0 tracks player victories while totalVictories index 1 tracks machine victories, index 2 tracks total games

    for (;;) {
        machineHandValue = machineLogic(machineHand);
        playerHandValue = initialDrawLogic(playerHand);
        for (;;) {
            std::cout << "Your current hand value is " << playerHandValue << '\n';
            std::cout << "Would you like to 1:exit 2:draw a card 3:call 4:reset 5:show number of games    ";
            std::cin >> controlLogic;

            switch (controlLogic) {
                case 1:
                    return 0;
                    break;
                case 2:
                    cardDrawLogic(playerHand);
                    std::cout << playerHand[0] << playerHand[1] << playerHand[2] << playerHand[3] << playerHand[4] << playerHand[5] << '\n';        //prints player hand to terminal
                    break;
                case 3:
                    goto playerCall;
                case 4:
                    cards = "223344556677889900jjqqkkaa223344556677889900jjqqkkaa";
                    totalVictories [0] = 0;
                    totalVictories [1] = 0;

                    //fill not working???
                    for (int i = handSize; i >= 0; i--) {
                        playerHand[i] = 'n';
                    }
                    for (int i = handSize; i >= 0; i--) {
                        machineHand[i] = 'n';
                    }

                    playerHandValue = 0;
                    machineHandValue = 0;
                    break;
                case 5:
                    std::cout << "Number of player victories : " << totalVictories[0] << '\n' << "Number of machine victories : " << totalVictories[1] << '\n' << "Total games : " << totalVictories[2] << '\n';
                    break;
                default:
                    std::cout << "Not a valid input";
                    break;
            }
            playerHandValue = playerCardLogic(playerHand);
            if (playerHandValue > 21) {
                std::cout << "You are bust!" << '\n';
                goto playerCall;
            }
        }
    playerCall:
    victoryLogic(playerHandValue, machineHandValue, totalVictories, playerHand, machineHand);
    }
};

int initialDrawLogic(char playerHand[]){
    short randomValue;
    char currentCard;

    for (int i = 0 ;i < 2 ;i++) {
        if(cards.length() <= 0){
            cards = "223344556677889900jjqqkkaa223344556677889900jjqqkkaa";
        }
        randomValue = rand() % cards.length();
        currentCard = cards.at(randomValue);
        playerHand[i] = currentCard;
        cards.erase(randomValue, 1);
    }

    std::cout << "You drew " << playerHand[0] << " and " << playerHand[1] << '\n';

;
    return playerCardLogic(playerHand);
}

char cardDrawLogic(char playerHand[]) {
    short randomValue;
    char currentCard;

    if(cards.length() <= 0){
        cards = "223344556677889900jjqqkkaa223344556677889900jjqqkkaa";
    }

    randomValue = rand() % cards.length();
    currentCard = cards.at(randomValue);

    int i {};
    while (currentCard != 'n') {
        playerHand[i] == 'n' ? playerHand[i] = currentCard, currentCard = 'n': i++;
        if (i > handSize) {
            std::cout << '\n' << "Hand Full" << '\n';
            return 0;
        }
    }

    cards.erase(randomValue, 1);

    return 0;
}

int playerCardLogic (char playerHand[]) {
    int playerHandValue {};
    int playerAce {};
    for (int i = 0; i <= handSize; i++) {                
        switch (playerHand[i]) {
            case '2':
                playerHandValue += 2;
                break;
            case '3':
                playerHandValue += 3;
                break;
            case '4':
                playerHandValue += 4;
                break;
            case '5':
                playerHandValue += 5;
                break;
            case '6':
                playerHandValue += 6;
                break;
            case '7':
                playerHandValue += 7;
                break;
            case '8':
                playerHandValue += 8;
                break;
            case '9':
                playerHandValue += 9;
                break;
            case '0':
                playerHandValue += 10;
                break;
            case 'j':
                playerHandValue += 10;
                break;
            case 'q':
                playerHandValue += 10;
                break;
            case 'k':
                playerHandValue += 10;
                break;
            case 'a':
                playerAce++;
                break;
            case 'n':
                break;
            default:
                std::cout << "error" << '\n';
                break;
        }  
    }
    for (int i = playerAce; i > 0; i--) {
        playerHandValue > 10 ? playerHandValue += 1 : playerHandValue += 11;
    }
    return playerHandValue;
};

char machineLogic (char machineHand[]) {
    int machineHandValue {};
    short randomValue {};
    char currentCard {};
    int machineAce {};
    int i {};

    while (machineHandValue <= 14){
        machineHandValue = 0;
        if(cards.length() <= 0){
            cards = "223344556677889900jjqqkkaa223344556677889900jjqqkkaa";
        }   
        randomValue = rand() % cards.length();
        currentCard = cards.at(randomValue);

        if (i >= handSize) {
            break;       
        }
        else {
            cards.erase(randomValue, 1);
        }

        machineHand[i] = currentCard;
        currentCard = 'n';
        for (int n = handSize; n >= 0; n--) {
            switch (machineHand[n]) {
                case '2':
                    machineHandValue += 2;
                    break;
                case '3':
                    machineHandValue += 3;
                    break;
                case '4':
                    machineHandValue += 4;
                    break;
                case '5':
                    machineHandValue += 5;
                    break;
                case '6':
                    machineHandValue += 6;
                    break;
                case '7':
                    machineHandValue += 7;
                    break;
                case '8':
                    machineHandValue += 8;
                    break;
                case '9':
                    machineHandValue += 9;
                    break;
                case '0':
                    machineHandValue += 10;
                    break;
                case 'j':
                    machineHandValue += 10;
                    break;
                case 'q':
                    machineHandValue += 10;
                    break;
                case 'k':
                    machineHandValue += 10;
                    break;
                case 'a':
                    machineAce++;
                    break;
                case 'n':
                    break;
                default:
                    std::cout << "error" << '\n';
                    break;
            }
        }   

        for (int n = machineAce; n > 0; n--) {
            machineHandValue <= 10 ? machineHandValue += 11 : machineHandValue += 1;
        }
        machineAce = 0;
        i++;
    }
    return machineHandValue;
}

void victoryLogic (int &playerHandValue, int &machineHandValue, int totalVictories[], char playerHand[], char machineHand[]) {
    if (playerHandValue > 21) {
        playerHandValue = 0;
    }
    if (machineHandValue > 21) {
        machineHandValue = 0;
    }

    if (playerHandValue > machineHandValue) {
        totalVictories[0]++;
        std::cout << '\n' << "Player Victory" << '\n' << '\n';
    }
    else if (playerHandValue < machineHandValue) {
        totalVictories[1]++;
        std::cout << '\n' << "Machine Victory" << '\n' << '\n';
    }
    else {
        std::cout << '\n' << "Tie" << '\n' << '\n';
    }
    
    totalVictories[2]++;
    for (int i = handSize; i >= 0; i--) {
        playerHand[i] = 'n';
    }
    for (int i = handSize; i >= 0; i--) {
        machineHand[i] = 'n';
    }

    playerHandValue = 0;
    machineHandValue = 0;
    return;
}

