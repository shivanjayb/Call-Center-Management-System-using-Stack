#include <iostream>
#include <graphics.h>
#include <string>
#include <sstream>
#include <ctime>
using namespace std;


char buffer[50];


struct Node {
    int data;
    Node* next;
};


void drawNode(int x, int y, int data, bool isSelected = false) {
    
    if (isSelected) {
        setcolor(YELLOW);
        setfillstyle(SOLID_FILL, YELLOW);
    } else {
        setcolor(WHITE);
        setfillstyle(SOLID_FILL, BLUE);
    }
    
   
    fillellipse(x, y, 30, 30);
    
    
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    setcolor(WHITE);
    sprintf(buffer, "%d", data);
    outtextxy(x - textwidth(buffer)/2, y - textheight(buffer)/2, buffer);
    
    
    setcolor(WHITE);
    line(x + 30, y, x + 60, y);
    line(x + 60, y, x + 55, y - 5);
    line(x + 60, y, x + 55, y + 5);
}


void visualizeList(Node* head, Node* selectedList = nullptr, bool gameMode = false) {
    cleardevice();
    
   
    setcolor(WHITE);
    rectangle(5, 5, 1345, 675);
    

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 4);
    outtextxy(310, 30, (char*)"Linked List Visualization");
    
    
    Node* current = head;
    Node* temp = selectedList;
    int x = 100, y = 150;
    int nodeCount = 0;

    while (current != nullptr) {
        
        bool isSelected = false;
        Node* check = temp;
        while (check != nullptr) {
            if (check->data == current->data) {
                isSelected = true;
                break;
            }
            check = check->next;
        }

        drawNode(x, y, current->data, isSelected);
        x += 100;
        nodeCount++;
        current = current->next;
        
       
        if (x > 1100) {
            x = 100;
            y += 100;
        }
    }

    
    if (head != nullptr) {
        setcolor(WHITE);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
        outtextxy(x - 20, y - 7, (char*)"NULL");
    } else {
        setcolor(RED);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);
        outtextxy(450, y, (char*)"List is Empty!");
    }

    
    setcolor(WHITE);
    line(5, 350, 1345, 350);

    
    if (!gameMode) {
        setcolor(GREEN);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
        outtextxy(50, 400, (char*)"1. Insert at Beginning");
        outtextxy(400, 400, (char*)"2. Insert at End");
        outtextxy(750, 400, (char*)"3. Delete Node");

        outtextxy(50, 450, (char*)"4. Search Node");
        outtextxy(350, 450, (char*)"5. Memory Game");
        outtextxy(650, 450, (char*)"6. Exit");
    }
}


Node* insertAtBeginning(Node* head, int data) {
    return new Node{data, head};
}


Node* insertAtEnd(Node* head, int data) {
    Node* newNode = new Node{data, nullptr};
    if (head == nullptr) return newNode;

    Node* current = head;
    while (current->next != nullptr) {
        current = current->next;
    }
    current->next = newNode;
    return head;
}

Node* deleteNode(Node* head, int data) {
    while (head != nullptr && head->data == data) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    Node* current = head;
    while (current != nullptr && current->next != nullptr) {
        if (current->next->data == data) {
            Node* temp = current->next;
            current->next = temp->next;
            delete temp;
        } else {
            current = current->next;
        }
    }
    return head;
}


Node* getMatchedNodes(Node* head, int data) {
    Node* dummy = nullptr;
    Node* tail = nullptr;

    while (head != nullptr) {
        if (head->data == data) {
            Node* match = new Node{head->data, nullptr};
            if (dummy == nullptr) {
                dummy = tail = match;
            } else {
                tail->next = match;
                tail = tail->next;
            }
        }
        head = head->next;
    }

    return dummy;
}


void deleteMatchList(Node* head) {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}


Node* generateRandomList(int length) {
    Node* head = nullptr;
    for (int i = 0; i < length; i++) {
        head = insertAtEnd(head, rand() % 10); 
    }
    return head;
}


void playMemoryGame(Node* &head) {
    int level = 1;
    int score = 0;
    bool gameOver = false;
    
   
    while (head != nullptr) {
        head = deleteNode(head, head->data);
    }
    
    while (!gameOver) {
        
        Node* originalList = generateRandomList(3 + level);
        Node* playerList = nullptr;
        
       
        visualizeList(originalList, nullptr, true);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);
        outtextxy(350, 400, (char*)"MEMORIZE THIS SEQUENCE!");
        
        char levelStr[50];
        sprintf(levelStr, "Level: %d", level);
        outtextxy(450, 450, levelStr);
        delay(2000 + (level * 500));
        
       
        visualizeList(nullptr, nullptr, true);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);
        outtextxy(350, 400, (char*)"REPEAT THE SEQUENCE!");
        outtextxy(300, 450, (char*)"Press numbers 0-9 to add nodes");
        outtextxy(400, 500, (char*)"Press ENTER when done");
        
       
        int num;
        char input;
        while (true) {
            if (kbhit()) {
                input = getch();
                if (input == 13) break; 
                if (isdigit(input)) {
                    num = input - '0';
                    playerList = insertAtEnd(playerList, num);
                    visualizeList(playerList, nullptr, true);
                }
            }
            delay(100);
        }
        
       
        Node* temp1 = originalList;
        Node* temp2 = playerList;
        bool match = true;
        
        while (temp1 != nullptr && temp2 != nullptr) {
            if (temp1->data != temp2->data) {
                match = false;
                break;
            }
            temp1 = temp1->next;
            temp2 = temp2->next;
        }
        
       
        if (temp1 != nullptr || temp2 != nullptr) {
            match = false;
        }
        
       
        visualizeList(originalList, playerList, true);
        if (match) {
            score += level * 10;
            setcolor(GREEN);
            outtextxy(400, 400, (char*)"CORRECT! +10 x Level");
            level++;
        } else {
            setcolor(RED);
            outtextxy(400, 400, (char*)"WRONG SEQUENCE!");
            gameOver = true;
        }
        
        setcolor(WHITE);
        char scoreStr[50];
        sprintf(scoreStr, "Score: %d", score);
        outtextxy(450, 450, scoreStr);
        
        char levelStr2[50];
        sprintf(levelStr2, "Level: %d", level);
        outtextxy(450, 500, levelStr2);
        delay(3000);
        
    
        while (originalList != nullptr) {
            originalList = deleteNode(originalList, originalList->data);
        }
        while (playerList != nullptr) {
            playerList = deleteNode(playerList, playerList->data);
        }
    }
    
    
    visualizeList(nullptr, nullptr, true);
    setcolor(RED);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 4);
    outtextxy(450, 300, (char*)"GAME OVER!");
    setcolor(WHITE);
    
    char finalScore[50];
    sprintf(finalScore, "FINAL SCORE: %d", score);
    outtextxy(450, 400, finalScore);
    delay(3000);
}

int main() {
    
    int gd = DETECT, gm;
    initwindow(1350, 680, (char*)"Linked List Visualizer");
    

    srand(time(0));
    
    Node* head = nullptr;
    Node* matched = nullptr;
    int choice, data;
    bool exitFlag = false;

    while (!exitFlag) {
        visualizeList(head, matched);
        deleteMatchList(matched);
        matched = nullptr;

        
        setcolor(WHITE);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
        outtextxy(50, 500, (char*)"Enter your choice (1-6): ");

       
        while (!kbhit()) {
            delay(100);
        }

        choice = getch() - '0';
        sprintf(buffer, "%d", choice);
        outtextxy(400, 500, buffer);

        switch (choice) {
            case 1:
                outtextxy(50, 550, (char*)"Enter data to insert at beginning: ");
                data = getch() - '0';
                sprintf(buffer, "%d", data);
                outtextxy(600, 550, buffer);
                delay(1000);
                head = insertAtBeginning(head, data);
                break;

            case 2:
                outtextxy(50, 550, (char*)"Enter data to insert at end: ");
                data = getch() - '0';
                sprintf(buffer, "%d", data);
                outtextxy(600, 550, buffer);
                delay(1000);
                head = insertAtEnd(head, data);
                break;

            case 3:
                if (head == nullptr) {
                    outtextxy(50, 550, (char*)"List is empty!");
                    delay(1000);
                    break;
                }
                outtextxy(50, 550, (char*)"Enter data to delete: ");
                data = getch() - '0';
                sprintf(buffer, "%d", data);
                outtextxy(600, 550, buffer);
                delay(1000);
                head = deleteNode(head, data);
                break;

            case 4:
                if (head == nullptr) {
                    outtextxy(50, 550, (char*)"List is empty!");
                    delay(1000);
                    break;
                }
                outtextxy(50, 550, (char*)"Enter data to search: ");
                data = getch() - '0';
                sprintf(buffer, "%d", data);
                outtextxy(600, 550, buffer);
                delay(1000);
                matched = getMatchedNodes(head, data);
                if (matched == nullptr) {
                    outtextxy(50, 600, (char*)"Data not found!");
                    delay(1000);
                }
                break;

            case 5:
                playMemoryGame(head);
                break;

            case 6:
                exitFlag = true;
                break;

            default:
                outtextxy(50, 550, (char*)"Invalid choice!");
                delay(1000);
        }
    }

    closegraph();
    return 0;
}