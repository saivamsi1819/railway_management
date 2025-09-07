#include <stdio.h>
#include <string.h>

typedef struct {
    char name[50]; // station name
} stop;

typedef struct {
    int seatnumber;
    char name[100]; // passenger name
    int age;
    char password[13];
    int segment;    // Added segment field
    int compartment; // Added compartment field
} passenger;

typedef struct {
    passenger pass[28]; // Maximum passengers per compartment
} compartment;

typedef struct {
    compartment com[4]; // Maximum compartments
} segment; // Represents the region between two stations

typedef struct {
    segment seg[6]; // Maximum segments
    int st_count;
    stop st[4]; // Maximum stops
} train;

typedef struct {
    train tr[5]; // Maximum trains
} trains;

void TRAIN(int a) {
    trains s_train = {0};  // Initialize all fields to zero


    s_train.tr[a].st_count = 4; // Total stops available


    int seat, age;
    char name[100];
    char rawpassword[20] = "password@123"; // Password for railway authorities
    char password[13];

    while (1) {
        int p;
        printf("\nEnter your choice (1-5):\n1. Display available seats\n2. Book seats\n3. Cancel seats\n4. Access passenger details\n5. Exit\n");
        scanf("%d", &p);

        switch (p) {
            case 1: {
                int s, c;
                printf("\nEnter your choice of segment (0-5): ");
                scanf("%d", &s);
                if (s < 0 || s >= 6) {
                    printf("Invalid segment!\n");
                    continue;
                }

                printf("\nEnter compartment (0-3): ");
                scanf("%d", &c);
                if (c < 0 || c >= 4) {
                    printf("Invalid compartment!\n");
                    continue;
                }
                
                printf("Segment %d, Compartment %d: \n", s, c);
                printf("\nSeat Availability:\n");
                
                for (int k = 0; k < 28; k++) {
                    if (s_train.tr[a].seg[s].com[c].pass[k].seatnumber == 0) {
                        printf("%2d ", k + 1); // Print available seat number (1-indexed)
                    } else {
                        printf(" R "); // Print "R" for reserved seats
                    }
                    if ((k + 1) % 4 == 0) {
                        printf("\n"); // New line every 4 seats
                    }
                }
                printf("\n");
                break;
            }

            case 2: {
                while (1) {
                    int s, c;
                    printf("\nEnter your choice of segment (0-5): ");
                    scanf("%d", &s);
                    if (s < 0 || s >= 6) {
                        printf("Invalid segment!\n");
                        continue;
                    }

                    printf("\nEnter compartment (0-3): ");
                    scanf("%d", &c);
                    if (c < 0 || c >= 4) {
                        printf("Invalid compartment!\n");
                        continue;
                    }

                    printf("\nEnter the seat number (1-28): ");
                    scanf("%d", &seat);
                    if (seat < 1 || seat > 28) {
                        printf("\nEnter a valid seat number:\n");
                        continue;
                    }

                    seat--; // Adjust for 0-indexing
                    if (s_train.tr[a].seg[s].com[c].pass[seat].seatnumber != 0) {
                        printf("\nSeat is already reserved.\n");
                    } else {
                        printf("\nEnter name of the passenger: ");
                        scanf("%s", name);
                        printf("\nEnter the age: ");
                        scanf("%d", &age);
                        printf("\nEnter the password: ");
                        scanf("%s", password);
                        
                        // Store passenger details
                        s_train.tr[a].seg[s].com[c].pass[seat].seatnumber = seat + 1; // Store seat number as 1-indexed
                        s_train.tr[a].seg[s].com[c].pass[seat].age = age;
                        strcpy(s_train.tr[a].seg[s].com[c].pass[seat].name, name);
                        strcpy(s_train.tr[a].seg[s].com[c].pass[seat].password, password);
                        s_train.tr[a].seg[s].com[c].pass[seat].segment = s; // Store segment
                        s_train.tr[a].seg[s].com[c].pass[seat].compartment = c; // Store compartment

                        printf("Booking successful!\n");
                        break;
                    }
                }
                break;
            }

            case 3: {
                int s, c;
                printf("\nEnter your choice of segment (0-5): ");
                scanf("%d", &s);
                if (s < 0 || s >= 6) {
                    printf("Invalid segment!\n");
                    continue;
                }

                printf("\nEnter compartment (0-3): ");
                scanf("%d", &c);
                if (c < 0 || c >= 4) {
                    printf("Invalid compartment!\n");
                    continue;
                }

                printf("\nEnter seat to cancel: ");
                scanf("%d", &seat);
                if (seat < 1 || seat > 28) {
                    printf("Invalid seat number!\n");
                    continue;
                }

                seat--; // Adjust for 0-indexing
                if (s_train.tr[a].seg[s].com[c].pass[seat].seatnumber == 0) {
                    printf("Seat is not reserved yet.\n");
                } else {
                    printf("\nEnter password to cancel the seat: ");
                    scanf("%s", password);
                    if (strcmp(s_train.tr[a].seg[s].com[c].pass[seat].password, password) == 0) {
                        s_train.tr[a].seg[s].com[c].pass[seat].seatnumber = 0; 
                        printf("\nYour seat is cancelled.\n");
                    } else {
                        printf("\nIncorrect password.\n");
                    }
                }
                break;
            }

            case 4: {
                printf("\nEnter password to access details of passengers: ");
                scanf("%s", password);
                if (strcmp(rawpassword, password) == 0) {
                    for (int i = 0; i < 6; i++) {
                        for (int j = 0; j < 4; j++) {
                            for (int k = 0; k < 28; k++) {
                                if (s_train.tr[a].seg[i].com[j].pass[k].seatnumber != 0) {
                                    printf("Segment: %d, Compartment: %d, Seat: %d, Name: %s, Age: %d\n", 
                                        s_train.tr[a].seg[i].com[j].pass[k].segment,
                                        s_train.tr[a].seg[i].com[j].pass[k].compartment,
                                        s_train.tr[a].seg[i].com[j].pass[k].seatnumber,
                                        s_train.tr[a].seg[i].com[j].pass[k].name,
                                        s_train.tr[a].seg[i].com[j].pass[k].age);
                                }
                            }
                        }
                    }
                } else {
                    printf("Incorrect password.\n");
                }
                break;
            }

            case 5:
                printf("\nExiting...\n");
                return;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}

int main() {

    printf("choose - 1 to select amaravthi express KRNL - HYD\n");
    printf("choose - 2 to select prasanthi express KRNL - VIZ\n");
    printf("choose - 3 to select kachiguda express KRNL - BZA\n");
    printf("choose - 4 to select venkatadhri express KRNL - TTD\n");
    printf("choose - 5 to select aurangabad express KRNL - GNT\n");
    printf("choose - 6 to exit.................\n");
while(1)
{
    printf("enter your choice of train: ");
    int v;
    scanf("%d", &v);

    if (v >= 1 && v <= 5) {
        printf("The available stops are ");
        if (v == 1) {
            printf("GADWAL and KACHIGUDA\n");
        } else if (v == 2) {
            printf("ELURU and RAJAMUNDARY\n");
        } else if (v == 3) {
            printf("NANDYALA and NARASARAOPETA\n");
        } else if (v == 4) {
            printf("DHONE and KADAPA\n");
        } else if (v == 5) {
            printf("VINUKONDA and CUMBUM\n");
        }
        TRAIN(v - 1); // Pass a zero-based index to TRAIN
    }else if(v==6){
        printf("exit");
      return 0;
    }

    else {
        printf("Invalid choice.\n");
    }
}

}