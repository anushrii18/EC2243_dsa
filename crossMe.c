
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 50

// ========================================
// PERSON STRUCTURE
// ========================================
typedef struct {
    int id;
    int weight;       // 1 = Normal, 2 = Heavy
} Person;

// ========================================
// QUEUE STRUCTURE (FIFO)
// ========================================
typedef struct {
    Person data[MAX];
    int front;
    int rear;
    int count;
} Queue;

// ========================================
// STACK STRUCTURE (LIFO)
// ========================================
typedef struct {
    Person data[MAX];
    int top;
} Stack;

// ========================================
// GAME VARIABLES
// ========================================
Queue waitingQueue;
Stack temporaryStack;

int bridgeHealth = 100;
int score = 0;
int bonus = 0;
int crossedCount = 0;
int totalPeople = 7;

int nextID = 8;
int gameOver = 0;
int heavyHandled = 0;

Person crossedPeople[MAX];
int crossedTotal = 0;

Person poppedPerson;
int hasPoppedPerson = 0;

// ========================================
// QUEUE INITIALIZATION
// ========================================
void initializeQueue(Queue *q) {
    q->front = 0;
    q->rear = -1;
    q->count = 0;
}

// ========================================
// STACK INITIALIZATION
// ========================================
void initializeStack(Stack *s) {
    s->top = -1;
}

// ========================================
// QUEUE ENQUEUE
// ========================================
int enqueue(Queue *q, Person p) {

    if (q->count == MAX) {
        printf("\nQueue is full!\n");
        return 0;
    }

    q->rear = (q->rear + 1) % MAX;
    q->data[q->rear] = p;
    q->count++;

    return 1;
}

// ========================================
// QUEUE DEQUEUE
// ========================================
int dequeue(Queue *q, Person *p) {

    if (q->count == 0) {
        printf("\nQueue is empty!\n");
        return 0;
    }

    *p = q->data[q->front];
    q->front = (q->front + 1) % MAX;
    q->count--;

    if (q->count == 0) {
        q->front = 0;
        q->rear = -1;
    }

    return 1;
}

// ========================================
// INSERT AT FRONT (USED FOR RESTORING)
// ========================================
int enqueueFront(Queue *q, Person p) {

    if (q->count == MAX) {
        return 0;
    }

    if (q->count == 0) {
        q->front = 0;
        q->rear = 0;
    } else {
        q->front = (q->front - 1 + MAX) % MAX;
    }

    q->data[q->front] = p;
    q->count++;

    return 1;
}

// ========================================
// STACK PUSH
// ========================================
int push(Stack *s, Person p) {

    if (s->top == MAX - 1) {
        printf("\nStack is full!\n");
        return 0;
    }

    s->top++;
    s->data[s->top] = p;

    return 1;
}

// ========================================
// STACK POP
// ========================================
int pop(Stack *s, Person *p) {

    if (s->top == -1) {
        printf("\nStack is empty!\n");
        return 0;
    }

    *p = s->data[s->top];
    s->top--;

    return 1;
}

// ========================================
// DISPLAY PERSON
// ========================================
void displayPerson(Person p) {

    printf("P%d [%s]",
           p.id,
           p.weight == 2 ? "HEAVY" : "NORMAL");
}

// ========================================
// DISPLAY QUEUE
// ========================================
void displayQueue() {

    printf("\n========== WAITING QUEUE (FIFO) ==========\n");

    if (waitingQueue.count == 0) {
        printf("Queue is empty.\n");
        return;
    }

    printf("FRONT -> ");

    int i, index;

    for (i = 0; i < waitingQueue.count; i++) {

        index = (waitingQueue.front + i) % MAX;

        displayPerson(waitingQueue.data[index]);

        printf(" -> ");
    }

    printf("REAR\n");
}

// ========================================
// DISPLAY STACK
// ========================================
void displayStack() {

    printf("\n========== TEMPORARY STACK (LIFO) ==========\n");

    if (temporaryStack.top == -1) {
        printf("Stack is empty.\n");
        return;
    }

    int i;

    for (i = temporaryStack.top; i >= 0; i--) {

        if (i == temporaryStack.top)
            printf("TOP -> ");

        displayPerson(temporaryStack.data[i]);
        printf("\n");
    }

    printf("BOTTOM\n");
}

// ========================================
// DISPLAY CROSSED PEOPLE
// ========================================
void displayCrossed() {

    printf("\n========== PEOPLE WHO CROSSED ==========\n");

    if (crossedTotal == 0) {
        printf("Nobody has crossed yet.\n");
        return;
    }

    int i;

    for (i = 0; i < crossedTotal; i++) {
        displayPerson(crossedPeople[i]);
        printf("\n");
    }
}

// ========================================
// DISPLAY ALL PEOPLE
// ========================================
void displayAllPeople() {

    displayQueue();
    displayStack();
    displayCrossed();
}

// ========================================
// DISPLAY BRIDGE STATUS
// ========================================
void displayStatus() {

    printf("\n========================================\n");
    printf("         CROSS ME - GAME STATUS\n");
    printf("========================================\n");

    printf("Bridge Health : %d%%\n", bridgeHealth);
    printf("Score        : %d\n", score);
    printf("Stack Bonus  : %d\n", bonus);
    printf("Crossed     : %d / %d\n",
           crossedCount, totalPeople);

    printf("----------------------------------------\n");

    if (bridgeHealth > 60)
        printf("Bridge Status: SAFE\n");
    else if (bridgeHealth > 30)
        printf("Bridge Status: WARNING\n");
    else
        printf("Bridge Status: CRITICAL\n");

    printf("========================================\n");
}

// ========================================
// INITIALIZE GAME
// ========================================
void initializeGame() {

    initializeQueue(&waitingQueue);
    initializeStack(&temporaryStack);

    bridgeHealth = 100;
    score = 0;
    bonus = 0;
    crossedCount = 0;
    crossedTotal = 0;
    totalPeople = 7;
    nextID = 8;

    gameOver = 0;
    heavyHandled = 0;
    hasPoppedPerson = 0;

    Person p;

    // Add 7 people
    for (int i = 1; i <= 7; i++) {

        p.id = i;

        // P4 is heavy
        if (i == 4)
            p.weight = 2;
        else
            p.weight = 1;

        enqueue(&waitingQueue, p);
    }

    printf("\nGame initialized successfully!\n");
    printf("Seven people are waiting on the left bank.\n");
}

// ========================================
// CROSS BRIDGE
// ========================================
void crossBridge() {

    if (gameOver) {
        printf("\nGame is over. Reset the game to play again.\n");
        return;
    }

    if (waitingQueue.count == 0) {
        printf("\nNo people are waiting in the queue!\n");
        return;
    }

    if (hasPoppedPerson) {
        printf("\nMove the popped person to the rear before crossing.\n");
        return;
    }

    Person p = waitingQueue.data[waitingQueue.front];

    int damage;

    if (p.weight == 2)
        damage = 50;
    else
        damage = 5;

    printf("\nNext person: ");
    displayPerson(p);
    printf("\n");

    printf("Bridge damage required: %d%%\n", damage);

    // Check bridge health BEFORE crossing
    if (bridgeHealth < damage) {

        printf("\nBridge does not have enough health!\n");
        printf("Crossing cancelled.\n");

        return;
    }

    // Remove from queue
    dequeue(&waitingQueue, &p);

    printf("\nCrossing bridge...\n");

    // Bridge damage
    bridgeHealth -= damage;

    // Crossing score
    score += 10;

    // Add to crossed list only if bridge survives
    crossedPeople[crossedTotal++] = p;
    crossedCount++;

    printf("P%d crossed successfully!\n", p.id);

    printf("Bridge health reduced by %d%%.\n", damage);

    // Stack strategy bonus
    if (p.weight == 2 && heavyHandled) {

        bonus += 25;
        score += 25;

        printf("Strategic Stack Bonus: +25 points!\n");
    }

    displayStatus();

    // Bridge reaching 0 means game over
    if (bridgeHealth == 0) {

        printf("\nBRIDGE COLLAPSED!\n");
        gameOver = 1;
        return;
    }

    // Win check
    if (crossedCount == totalPeople &&
        waitingQueue.count == 0 &&
        temporaryStack.top == -1 &&
        !hasPoppedPerson) {

        printf("\n========================================\n");
        printf("             YOU WIN!\n");
        printf("========================================\n");

        printf("Everyone crossed successfully!\n");
        printf("Final Score: %d\n", score);
        printf("Bonus Points: %d\n", bonus);
        printf("Bridge Health Remaining: %d%%\n", bridgeHealth);

        gameOver = 1;
    }
}

// ========================================
// PUSH PERSON TO STACK
// ========================================
void pushPersonToStack() {

    if (gameOver) {
        printf("\nGame is over!\n");
        return;
    }

    if (hasPoppedPerson) {
        printf("\nMove the popped person to the rear first.\n");
        return;
    }

    if (waitingQueue.count == 0) {
        printf("\nQueue is empty!\n");
        return;
    }

    if (temporaryStack.top != -1) {
        printf("\nStack already contains a person. Pop them first.\n");
        return;
    }

    Person p;

    printf("\nEnter person ID to push into Stack: ");
    scanf("%d", &p.id);

    // Find the person in the queue
    int found = 0;
    int i, index;

    for (i = 0; i < waitingQueue.count; i++) {

        index = (waitingQueue.front + i) % MAX;

        if (waitingQueue.data[index].id == p.id) {

            p = waitingQueue.data[index];
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nPerson not found in Queue!\n");
        return;
    }

    if (p.weight != 2) {
        printf("\nOnly the heavy person should be stored in Stack!\n");
        return;
    }

    // Remove person from queue by rebuilding queue
    Queue temp;
    initializeQueue(&temp);

    Person current;

    while (dequeue(&waitingQueue, &current)) {

        if (current.id != p.id) {
            enqueue(&temp, current);
        }
    }

    waitingQueue = temp;

    // Push to stack
    if (push(&temporaryStack, p)) {

        printf("\nP%d pushed into Stack successfully!\n", p.id);

        heavyHandled = 1;
    }
}

// ========================================
// POP PERSON FROM STACK
// ========================================
void popPersonFromStack() {

    if (gameOver) {
        printf("\nGame is over!\n");
        return;
    }

    if (hasPoppedPerson) {
        printf("\nMove the popped person to the rear first.\n");
        return;
    }

    if (pop(&temporaryStack, &poppedPerson)) {

        hasPoppedPerson = 1;

        printf("\nP%d popped from Stack successfully!\n",
               poppedPerson.id);

        printf("Now use Move to Rear.\n");
    }
}

// ========================================
// MOVE POPPED PERSON TO REAR
// ========================================
void moveToRear() {

    if (gameOver) {
        printf("\nGame is over!\n");
        return;
    }

    if (!hasPoppedPerson) {
        printf("\nPop a person from Stack first!\n");
        return;
    }

    if (enqueue(&waitingQueue, poppedPerson)) {

        printf("\nP%d moved to REAR of Queue successfully!\n",
               poppedPerson.id);

        hasPoppedPerson = 0;
    }
}

// ========================================
// ADD PERSON (CREATE)
// ========================================
void addPerson() {

    if (gameOver) {
        printf("\nGame is over!\n");
        return;
    }

    Person p;

    p.id = nextID++;
    p.weight = 1;

    if (enqueue(&waitingQueue, p)) {

        totalPeople++;

        printf("\nP%d added successfully!\n", p.id);
        printf("Weight: NORMAL\n");
    }
}

// ========================================
// DELETE PERSON (DELETE)
// ========================================
void deletePerson() {

    if (gameOver) {
        printf("\nGame is over!\n");
        return;
    }

    if (waitingQueue.count == 0) {
        printf("\nQueue is empty!\n");
        return;
    }

    int id;

    printf("\nEnter person ID to delete: ");
    scanf("%d", &id);

    Queue temp;
    initializeQueue(&temp);

    Person p;
    int found = 0;

    while (dequeue(&waitingQueue, &p)) {

        if (p.id == id) {
            found = 1;
        }
        else {
            enqueue(&temp, p);
        }
    }

    waitingQueue = temp;

    if (found) {

        totalPeople--;

        printf("\nP%d deleted successfully!\n", id);
    }
    else {
        printf("\nPerson not found!\n");
    }
}

// ========================================
// MENU
// ========================================
void displayMenu() {

    printf("\n\n========================================\n");
    printf("       CROSS ME - BRIDGE CHALLENGE\n");
    printf("========================================\n");

    printf("1.  Display All People\n");
    printf("2.  Cross Bridge\n");
    printf("3.  Push Heavy Person to Stack\n");
    printf("4.  Pop Person from Stack\n");
    printf("5.  Move Popped Person to Rear\n");
    printf("6.  Add Person (Enqueue)\n");
    printf("7.  Delete Person from Queue\n");
    printf("8.  Display Queue\n");
    printf("9.  Display Stack\n");
    printf("10. Game Status\n");
    printf("11. Reset Game\n");
    printf("0.  Exit\n");

    printf("========================================\n");
    printf("Enter your choice: ");
}

// ========================================
// MAIN FUNCTION
// ========================================
int main() {

    int choice;

    initializeGame();

    do {

        displayMenu();
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                displayAllPeople();
                break;

            case 2:
                crossBridge();
                break;

            case 3:
                pushPersonToStack();
                break;

            case 4:
                popPersonFromStack();
                break;

            case 5:
                moveToRear();
                break;

            case 6:
                addPerson();
                break;

            case 7:
                deletePerson();
                break;

            case 8:
                displayQueue();
                break;

            case 9:
                displayStack();
                break;

            case 10:
                displayStatus();
                break;

            case 11:
                initializeGame();
                break;

            case 0:
                printf("\nThank you for playing Cross Me!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 0);

    return 0;
}
