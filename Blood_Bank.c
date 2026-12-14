/*
 * The Blood Bank - completed implementation
 *
 * The program demonstrates four chapters:
 *   - Chapter 1: blood-bag management with a linked list;
 *   - Chapter 2: patient management with a FIFO queue;
 *   - Chapter 3: an optimized fridge with four sorted linked lists;
 *   - Chapter 4: a recursive family tree and compatible-donor search.
 *
 * Compile:       gcc -Wall -Wextra -std=c11 Blood_Bank.c -o blood_bank
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_BAG_COUNT 17
#define CH2_PATIENT_COUNT 8
#define FINAL_PATIENT_COUNT 8
#define FAMILY_PATIENT_ID 9000
#define FAMILY_DONATION_ID 10000
#define FAMILY_DONATION_DAYS 30
#define BLOOD_TYPE_COUNT 4

/* Seed of the random numbers.
 * With the supplied value 42, every run uses the same random data.
 * To try other data, change this value and recompile.
 * This is the only line outside PART 2 that you may edit. */
#define SEED 42

/* Structures */

typedef struct Bag {
    int id;                     /* positive and unique: 0 is never the id of a bag */
    char group[3];              /* "A", "B", "AB" or "O" */
    int days_left;              /* days remaining before expiration; 0 means expired */
    struct Bag* next;
} Bag;

typedef struct Patient {
    int id;
    char group[3];
    struct Patient* next;
} Patient;

typedef struct Queue {
    Patient* front;             /* next patient to be served */
    Patient* rear;              /* most recently arrived patient */
} Queue;

typedef struct Fridge {
    Bag* heads[BLOOD_TYPE_COUNT];   /* one sorted list per blood type */
} Fridge;

typedef struct Person {
    char name[30];
    char abo[2];                /* two alleles, each 'A', 'B' or 'O' (not a string) */
    struct Person* parents[2];
} Person;

/* Function declarations */

/* Functions to complete - Chapter 1 */
Bag* new_bag(int id, const char group[], int days_left);
void add_bag(Bag** head, Bag* bag);
void show_fridge_list(Bag* head);
int count_bags_list(Bag* head, const char group[]);
void remove_expired_list(Bag** head);

/* Functions to complete - Chapter 2 */
int queue_is_empty(Queue* queue);
int arrive(Queue* queue, int id, const char group[]);
Patient* next_patient(Queue* queue);
int can_give(const char donor_group[], const char patient_group[]);
int find_bag_list(Bag* head, const char patient_group[]);
Bag* take_bag_list(Bag** head, int id);
Bag* serve_list(Bag** head, Patient* patient);

/* Functions to complete - Chapter 3 */
void organize_fridge(Bag** head, Fridge* fridge);
void add_bag_sorted(Fridge* fridge, Bag* bag);
void show_fridge(Fridge* fridge);
int count_bags(Fridge* fridge, const char group[]);
void remove_expired(Fridge* fridge);
Bag* serve(Fridge* fridge, Patient* patient);

/* Functions to complete - Chapter 4 */
Person* create_family(int level, char* names[7], int* name_index);
const char* blood_group(Person* person);
void print_family(Person* person, int level);
void free_family(Person* person);
Person* find_donors_recursive(Person* current, Person* patient);

/* Provided helpers (already written) */
const char* random_group(void);
int random_days_left(void);
void free_bag_list(Bag* head);
void free_queue(Queue* queue);
void add_random_patients(Queue* queue, int count, int first_id);
void add_random_bags_to_list(Bag** head, int count, int* next_id);
void serve_list_queue(Queue* queue, Bag** head);
int blood_type_index(const char group[]);
void free_fridge(Fridge* fridge);
void serve_optimized_queue(Queue* queue, Fridge* fridge, Person* family);

/* ====================================================================
 *  PART 1 - main(): calls the functions of each chapter, in order
 * ==================================================================== */

int main(void)
{
    Bag* initial_head = NULL;
    Fridge fridge = {{NULL, NULL, NULL, NULL}}; /* the four list heads start at NULL */
    Queue chapter2_queue = {NULL, NULL};
    Queue final_queue = {NULL, NULL};
    Person* family = NULL;
    char* family_names[7] = {
        "Alex", "Sam", "Elena", "Karim", "Nina", "Leila", "Omar"
    };
    int name_index = 0;
    int next_bag_id = 1;
    int new_bag_days[5] = {12, 25, 0, 18, 0};   /* days left of the five new O bags */
    char family_test_alleles[2] = {'B', 'A'};   /* the patient is BO, then AO */
    Bag* bag;
    int i;

    srand(SEED);   /* the only call to srand() in the program */
    printf("Random seed: %d\n", SEED);

    // Chapter 1
    printf("\n========== CHAPTER 1: THE FRIDGE ==========\n");
    add_random_bags_to_list(&initial_head, INITIAL_BAG_COUNT, &next_bag_id);
    /* Test of remove_expired_list(): the first bag, the bag in the middle
     * and the last bag of the list expire. */
    bag = initial_head;
    for (i = 1; bag != NULL; ++i) {
        if (i == 1 || i == (INITIAL_BAG_COUNT + 1) / 2 || bag->next == NULL) {
            bag->days_left = 0;
        } else if (i == 2) {
            bag->days_left = 5;    /* keep one usable bag at the head */
        } else if (i == 3) {
            bag->days_left = 10;   /* keep a second bag for the Chapter 2 test */
        }
        bag = bag->next;
    }
    show_fridge_list(initial_head);
    printf("Number of O bags: %d\n", count_bags_list(initial_head, "O"));
    remove_expired_list(&initial_head);
    printf("Fridge after removing expired bags:\n");
    show_fridge_list(initial_head);

    // Chapter 2
    printf("\n========== CHAPTER 2: THE EMERGENCY ROOM ==========\n");
    /* Test of find_bag_list(): the second bag expires, so no patient may
     * receive it and it stays in the list. */
    if (initial_head != NULL && initial_head->next != NULL) {
        initial_head->next->days_left = 0;
        printf("Bag %d has just expired (0 days left).\n", initial_head->next->id);
    }
    if (arrive(&chapter2_queue, 1, "AB") != 0) {
        fprintf(stderr, "Could not add patient 1 to the queue.\n");
    }
    add_random_patients(&chapter2_queue, CH2_PATIENT_COUNT - 1, 2);
    serve_list_queue(&chapter2_queue, &initial_head);
    printf("Unsorted fridge after Chapter 2 service:\n");
    show_fridge_list(initial_head);

    // Chapter 3
    printf("\n========== CHAPTER 3: OPTIMIZING THE FRIDGE ==========\n");
    organize_fridge(&initial_head, &fridge);
    printf("Organized fridge:\n");
    show_fridge(&fridge);
    remove_expired(&fridge);
    printf("Fridge after removing expired bags:\n");
    show_fridge(&fridge);

    /* Test of add_bag_sorted(): first insert 12 days, then 25 days so the
     * second bag goes at the end. The two 0-day bags go at the beginning,
     * and 18 days is inserted between 12 and 25. The two expired bags are
     * left for serve() to remove. */
    for (i = 0; i < 5; ++i) {
        bag = new_bag(next_bag_id++, "O", new_bag_days[i]);
        if (bag != NULL) {
            add_bag_sorted(&fridge, bag);
        }
    }
    printf("Fridge after adding five new O bags (12, 25, 0, 18 and 0 days left):\n");
    show_fridge(&fridge);
    printf("Number of O bags: %d\n", count_bags(&fridge, "O"));

    // Chapter 4
    printf("\n========== CHAPTER 4: THE FAMILY TREE ==========\n");
    family = create_family(0, family_names, &name_index);
    if (family != NULL) {
        printf("Patient's family tree:\n");
        print_family(family, 0);
    } else {
        fprintf(stderr, "The family tree could not be created.\n");
    }

    if (arrive(&final_queue, 101, "AB") != 0) {
        fprintf(stderr, "Could not add patient 101 to the queue.\n");
    }
    add_random_patients(&final_queue, FINAL_PATIENT_COUNT - 1, 102);
    serve_optimized_queue(&final_queue, &fridge, family);

    /* Test of the donor search: the fridge is emptied before the family
     * patient arrives, so serve() finds no bag for this patient.
     * The search is done twice: the patient's alleles are set by hand to
     * BO (group B), then to AO (group A). */
    printf("\nThe remaining bags are sent to another hospital:\n");
    show_fridge(&fridge);
    free_fridge(&fridge);
    if (family != NULL) {
        for (i = 0; i < 2; ++i) {
            family->abo[0] = family_test_alleles[i];
            family->abo[1] = 'O';
            printf("\nFamily test %d: the patient's alleles are set to %cO (group %s).\n",
                   i + 1, family->abo[0], blood_group(family));
            if (arrive(&final_queue, FAMILY_PATIENT_ID, blood_group(family)) != 0) {
                fprintf(stderr, "Could not add the family patient to the queue.\n");
            }
            serve_optimized_queue(&final_queue, &fridge, family);
        }
    }

    // Free remaining memory
    free_queue(&chapter2_queue);
    free_queue(&final_queue);
    free_bag_list(initial_head); /* normally NULL after organize_fridge() */
    free_fridge(&fridge);
    free_family(family);

    printf("\nAll remaining allocated memory has been released.\n");
    return 0;
}

/* ====================================================================
 *  PART 2 - FUNCTIONS TO COMPLETE (Chapters 1 to 4)
 *  Each function below is a stub: it compiles but does nothing yet.
 *  Replace its body. The (void) lines only silence "unused parameter"
 *  warnings: delete them once you use the parameter.
 *  You may add helper functions of your own in this part.
 * ==================================================================== */

/* ---------- Chapter 1 ---------- */
// 1.1
Bag* new_bag(int id, const char group[], int days_left)
{
    if (group == NULL || (strcmp(group, "A") != 0 &&
                          strcmp(group, "B") != 0 &&
                          strcmp(group, "AB") != 0 &&
                          strcmp(group, "O") != 0)) {
        return NULL;
    }

    Bag* bag = malloc(sizeof(Bag));
    if (bag == NULL) return NULL;

    bag->id = id;
    snprintf(bag->group, sizeof(bag->group), "%s", group); //copies the text into group and adds \0 to the text stops
    bag->days_left = days_left;
    bag->next = NULL;
    return bag;
}

// 1.2  (insert at the beginning: the new bag becomes the head)
void add_bag(Bag** head, Bag* bag)
{
    if (head == NULL || bag == NULL) return;

    bag->next = *head; //old head comes after the new bag
    *head = bag; // the new bag is now the head
}

// 1.3
void show_fridge_list(Bag* head)
{
    if (head == NULL){
        printf("(no bags)\n");
        return;
    }
    Bag* curr = head;
    while (curr != NULL){
        printf("Bag %d: %s (%d days left)\n", curr->id, curr->group, curr->days_left);
        curr = curr->next;
    }
}

// 1.4
int count_bags_list(Bag* head, const char group[]) //finds how many bags of a group
{
    if (group == NULL) return 0;

    int count = 0;
    Bag* curr = head;
    while (curr != NULL){
        if (strcmp(curr->group, group) == 0) count++; //increasing the count when we find a bag with the group we're searching
        curr = curr->next;
    }
    return count;
}

// 1.5
void remove_expired_list(Bag** head)
{
    if (head == NULL) return;

    Bag** curr = head;
    while (*curr != NULL){
        if ((*curr)->days_left == 0){ //parentheses for the ponter
            Bag* expired = *curr; //temporary pointer
            *curr = expired->next;
            free(expired);
        }else {
            curr = &(*curr)->next; //not *curr = (*curr)->next cuz this changes the list but using & moves the pointer
        }
    }
}

/* ---------- Chapter 2 ---------- */
// 2.1
int queue_is_empty(Queue* queue)
{
    if (queue == NULL || queue->front == NULL) return 1; //front is referring to the first patient to be served, if no patient is waiting then the waiting room is empty
    else return 0; //front points at a patient so it's not empty
    //also works with rear = 0
}

// 2.2
int arrive(Queue* queue, int id, const char group[])
{
    if (queue == NULL || group == NULL) return 1;

    Patient* patient = malloc(sizeof(Patient));
    if (patient == NULL) return 1; //returns 1 if allocation fails

    patient->id = id;
    snprintf(patient->group, sizeof(patient->group), "%s", group); //to copy the group and stops
    patient->next = NULL;

    if (queue_is_empty(queue)) queue->front = patient; //the first and last patient
    else queue->rear->next = patient; //putting the patient at the next of current rear
    queue->rear = patient; //updating rear to the last patient arriving
    return 0;
}

// 2.3
Patient* next_patient(Queue* queue)
{ //we'll basically delete from the queue
    Patient* patient;
    if (queue == NULL) return NULL;
    if (queue_is_empty(queue)) return NULL; //no next patients
    patient = queue->front; //assigning the first patient in line to patient
    queue->front = patient->next; //th*e front moves to the one after current patient
    if (queue->front == NULL) queue->rear = NULL; //nobody left rear has to be updated to null
    return patient;
}

// 2.4  (first argument: the donor's group; second argument: the patient's group)
int can_give(const char donor_group[], const char patient_group[])
{
    if (donor_group == NULL || patient_group == NULL) return 0;
    if (strcmp(donor_group, "O") == 0) return 1; //O can give to everyone
    if (strcmp(patient_group, "AB") == 0) return 1; //AB can take from everyone
    return strcmp(donor_group, patient_group) == 0; //every other case needs both groups to be compatible so returning the result of comparision
}

// 2.5  (returns the id of the chosen bag, or 0 if there is none; the list is not modified)
int find_bag_list(Bag* head, const char patient_group[])
{
    int best_id = 0;
    int best_days = 0;
    Bag* curr = head;

    while (curr != NULL){
        if (curr->days_left > 0 && can_give(curr->group, patient_group)) { //if compatible and not expired
            if (best_id == 0 || curr->days_left < best_days) { //picks the id and days of the first bag and compares the days of the rest
                best_id = curr->id;
                best_days = curr->days_left; //updating both id and daysleft
            }          
        }
        curr = curr->next; //incrementing curr
    } return best_id;
}

// 2.6  (returns NULL if no bag has this id)
Bag* take_bag_list(Bag** head, int id)
{
    Bag** curr = head;
    while (*curr != NULL) {
        if ((*curr)->id == id){
            Bag* found = *curr; //the matching bag assigned to found
            *curr = found->next; //skipping the found
            return found;
        } curr = &(*curr)->next;
    } return NULL; //if no id matches (when find_bag_list returns the very first 0)
}

// 2.7
Bag* serve_list(Bag** head, Patient* patient)
{
    if (head == NULL || patient == NULL) return NULL;

    int id = find_bag_list(*head, patient->group);
    Bag* bag = take_bag_list(head, id);

    if (bag == NULL) {
        printf("Patient %d (%s): no compatible bag available.\n", patient->id, patient->group);
        return NULL;
    }
    printf("Patient %d (%s) receives bag %d (%s).\n", patient->id, patient->group, bag->id, bag->group);
    return bag;
}

/* ---------- Chapter 3 ---------- */
// 3.1
void organize_fridge(Bag** head, Fridge* fridge)
{
    if (head == NULL || fridge == NULL)
        return;

    Bag* bag;

    while (*head != NULL)
    {
        bag = *head;
        *head = (*head)->next;
        bag->next = NULL;

        add_bag_sorted(fridge, bag);
    }
}

// 3.2
void add_bag_sorted(Fridge* fridge, Bag* bag)
{
    if (fridge == NULL || bag == NULL)
        return;

    int index = blood_type_index(bag->group);

    if (index == -1)
        return;

    Bag** curr = &fridge->heads[index];

    while (*curr != NULL && (*curr)->days_left <= bag->days_left)
    {
        curr = &(*curr)->next;
    }

    bag->next = *curr;
    *curr = bag;
}

// 3.3
void show_fridge(Fridge* fridge)
{
    if (fridge == NULL)
        return;

    const char* groups[4] = {"O", "A", "B", "AB"};

    for (int i = 0; i < BLOOD_TYPE_COUNT; i++)
    {
        printf("%s bags:\n", groups[i]);

        Bag* curr = fridge->heads[i];

        if (curr == NULL)
            printf("(no bags)\n");

        while (curr != NULL)
        {
            printf("Bag %d: %s (%d days left)\n",
                   curr->id, curr->group, curr->days_left);

            curr = curr->next;
        }
    }
}

// 3.4
int count_bags(Fridge* fridge, const char group[])
{
    if (fridge == NULL || group == NULL)
        return 0;

    int index = blood_type_index(group);

    if (index == -1)
        return 0;

    int count = 0;
    Bag* curr = fridge->heads[index];

    while (curr != NULL)
    {
        count++;
        curr = curr->next;
    }

    return count;
}

// 3.5
void remove_expired(Fridge* fridge)
{
    if (fridge == NULL)
        return;

    for (int i = 0; i < BLOOD_TYPE_COUNT; i++)
    {
        while (fridge->heads[i] != NULL &&
               fridge->heads[i]->days_left == 0)
        {
            Bag* expired = fridge->heads[i];

            fridge->heads[i] = expired->next;

            free(expired);
        }
    }
}

// 3.6
Bag* serve(Fridge* fridge, Patient* patient)
{
    if (fridge == NULL || patient == NULL)
        return NULL;

    remove_expired(fridge);

    int best_index = -1;
    int best_days = 0;

    for (int i = 0; i < BLOOD_TYPE_COUNT; i++)
    {
        Bag* curr = fridge->heads[i];

        if (curr != NULL &&
            can_give(curr->group, patient->group))
        {
            if (best_index == -1 ||
                curr->days_left < best_days)
            {
                best_index = i;
                best_days = curr->days_left;
            }
        }
    }

    if (best_index == -1)
    {
        printf("Patient %d (%s): no compatible bag available.\n",
               patient->id, patient->group);

        return NULL;
    }

    Bag* bag = fridge->heads[best_index];

    fridge->heads[best_index] = bag->next;

    bag->next = NULL;

    printf("Patient %d (%s) receives bag %d (%s).\n",
           patient->id, patient->group, bag->id, bag->group);

    return bag;
}

// Test bag
Bag* create_test_bag(int id, int days_left)
{
    Bag* bag = malloc(sizeof(Bag));
    if (bag == NULL)
        return NULL;

    bag->id = id;
    strcpy(bag->group, "O");
    bag->days_left = days_left;
    bag->next = NULL;

    return bag;
}

/* ---------- Chapter 4 ---------- */
// 4.1
Person* create_family(int level, char* names[7], int* name_index)
{
    if (names == NULL || name_index == NULL || *name_index < 0 ||
        *name_index >= 7 || level < 0 || level > 2) {
        return NULL;
    }

    Person* person = malloc(sizeof(Person));

    if (person == NULL){
        return NULL;
    }
     /* the name is given first, so names follow the top-down order of the diagram */
    snprintf(person->name, sizeof person->name, "%s", names[*name_index]);  //*name_index = gives the current number
    (*name_index)++;    
    person->parents[0] = NULL;  //
    person->parents[1] = NULL;

    if (level == 2) {   /* base case: a grandparent, random alleles */
        const char alleles[3] = {'A', 'B', 'O'};

        person->abo[0] = alleles[rand() % 3];   //rand()%3 gives 0, 1 or 2
        person->abo[1] = alleles[rand() % 3];
        return person;
    }

    person->parents[0] = create_family(level + 1, names, name_index);
    if (person->parents[0] == NULL) {
        free(person);
        return NULL;
    }
    person->parents[1] = create_family(level + 1, names, name_index);
    if (person->parents[1] == NULL) {
        free_family(person->parents[0]);
        free(person);
        return NULL;
    }

    /* the parents exist now: inherit one random allele from each */
    person->abo[0] = person->parents[0]->abo[rand() % 2];
    person->abo[1] = person->parents[1]->abo[rand() % 2];
    return person;
}

// 4.2  (return a string literal, never the address of a local array)
const char* blood_group(Person* person)
{
    if (person == NULL) return "Unknown";

    int has_A = person->abo[0] == 'A' || person->abo[1] == 'A';
    int has_B = person->abo[0] == 'B' || person->abo[1] == 'B';

    if (has_A && has_B){
        return "AB";
    }else if (has_A){
        return "A";
    }else if (has_B){
        return "B";
    }else{
        return "O";
    }    
}

// 4.3
void print_family(Person* person, int level)
{
    if (person == NULL) {
        return;
    }

    printf("%*s%s: %s (%c%c)\\n",
           level * 4, "", person->name, blood_group(person),
           person->abo[0], person->abo[1]);

    print_family(person->parents[0], level + 1);
    print_family(person->parents[1], level + 1);
}

// 4.4
void free_family(Person* person)
{
    if (person == NULL) { // base case
        return;
    }

    free_family(person->parents[0]); // free the left parent subtree
    free_family(person->parents[1]); // free the right parent subtree
    free(person);                    // free the current person
}

// 4.5
Person* find_donors_recursive(Person* current, Person* patient)
{
     if (current == NULL || patient == NULL) return NULL;

     Person* first = NULL;
     Person* from_left;
     Person* from_right;

    if (current == NULL) return NULL;                 // base case

    if (current != patient &&                         // never test the patient
        can_give(blood_group(current), blood_group(patient))) {
        printf("Compatible relative: %s (%s)\n",
               current->name, blood_group(current));
        first = current;
    }

    from_left  = find_donors_recursive(current->parents[0], patient);
    from_right = find_donors_recursive(current->parents[1], patient);

    if (first != NULL){
        return first;           // me first
    }
    if (from_left != NULL){
        return from_left;          // then left side
    }
    return from_right; 
}

/* ====================================================================
 *  PART 3 - PROVIDED HELPERS (already written: do not modify)
 * ==================================================================== */

/* ---------- Used by several chapters ---------- */
const char* random_group(void)
{
    const char* groups[BLOOD_TYPE_COUNT] = {"O", "A", "B", "AB"};
    return groups[rand() % BLOOD_TYPE_COUNT];
}

int random_days_left(void)
{
    return rand() % 21;          /* 0 through 20, inclusive */
}

void free_bag_list(Bag* head)
{
    while (head != NULL) {
        Bag* next = head->next;
        free(head);
        head = next;
    }
}

void free_queue(Queue* queue)
{
    Patient* patient;

    while ((patient = next_patient(queue)) != NULL) {
        free(patient);
    }
}

void add_random_patients(Queue* queue, int count, int first_id)
{
    int i;

    for (i = 0; i < count; ++i) {
        if (arrive(queue, first_id + i, random_group()) != 0) {
            fprintf(stderr, "Could not add patient %d to the queue.\n",
                    first_id + i);
        }
    }
}

/* ---------- Chapter 1 ---------- */
void add_random_bags_to_list(Bag** head, int count, int* next_id)
{
    int i;

    for (i = 0; i < count; ++i) {
        /* drawn one by one so that a seed always gives the same bags */
        const char* group = random_group();
        int days_left = random_days_left();
        Bag* bag = new_bag((*next_id)++, group, days_left);

        if (bag == NULL) {
            fprintf(stderr, "Could not allocate a blood bag.\n");
            continue;
        }
        add_bag(head, bag);
    }
}

/* ---------- Chapter 2 ---------- */
void serve_list_queue(Queue* queue, Bag** head)
{
    while (!queue_is_empty(queue)) {
        Patient* patient = next_patient(queue);
        Bag* used_bag;

        if (patient == NULL) {
            break;
        }
        used_bag = serve_list(head, patient);
        free(used_bag);
        free(patient);
    }
}

/* ---------- Chapter 3 ---------- */
int blood_type_index(const char group[])
{
    if (group == NULL) {
        return -1;
    }
    if (strcmp(group, "O") == 0) {
        return 0;
    }
    if (strcmp(group, "A") == 0) {
        return 1;
    }
    if (strcmp(group, "B") == 0) {
        return 2;
    }
    if (strcmp(group, "AB") == 0) {
        return 3;
    }
    return -1;
}

void free_fridge(Fridge* fridge)
{
    int i;

    for (i = 0; i < BLOOD_TYPE_COUNT; ++i) {
        free_bag_list(fridge->heads[i]);
        fridge->heads[i] = NULL;
    }
}

/* ---------- Chapter 4 ---------- */
void serve_optimized_queue(Queue* queue, Fridge* fridge, Person* family)
{
    while (!queue_is_empty(queue)) {
        Patient* patient = next_patient(queue);
        Bag* used_bag;

        if (patient == NULL) {
            break;
        }
        used_bag = serve(fridge, patient);

        if (patient->id == FAMILY_PATIENT_ID && used_bag == NULL) {
            Person* donor;

            printf("\nNo compatible bag is currently available for the family patient.\n");
            printf("Searching the family tree for compatible donors...\n");
            donor = find_donors_recursive(family, family);

            if (donor != NULL) {
                Bag* donated_bag = new_bag(FAMILY_DONATION_ID,
                                           blood_group(donor),
                                           FAMILY_DONATION_DAYS);

                if (donated_bag != NULL) {
                    printf("A donation from %s (%s) is added to the fridge.\n",
                           donor->name, blood_group(donor));
                    add_bag_sorted(fridge, donated_bag);
                    used_bag = serve(fridge, patient);
                } else {
                    printf("The donated bag could not be allocated.\n");
                }
            } else {
                printf("No compatible family donor was found.\n");
            }
        }

        free(used_bag);
        free(patient);
    }
}
