#include <stdio.h>
#include "LogicMath.h"
#include "variety.h"
#include "HashSet.h"
#include "Forks.h"
#include "MapHash.h"
#include "HashMap.h"
#include "LFUCache.h"
#include "LFUCacheTests.h"

/**
 * @brief Prints the task selection menu.
 */
static void print_menu(void) {
    cout << "\n=== Laboratory Work 2 ===\n";
    cout << "Select a task:\n";
    cout << "1. Task 1 - Boolean Expression Parser\n";
    cout << "2. Task 2 - HashSet\n";
    cout << "3. Task 3 - Set Partitioning\n";
    cout << "4. Task 4 - Subarrays with Given Sum\n";
    cout << "5. Task 5 - Binary Search Tree\n";
    cout << "6. Task 6 - Hash Tables (Tests)\n";
    cout << "7. Task 7 - LFU Cache\n";
    //printf("8. Task 6 - Tree Descendants (Main)\n");
    printf("0. Exit\n");
    printf("Enter task number: ");
}

/**
 * @brief Main function of the program.
 * 
 * Implements CLI menu for selecting and running tasks.
 * All data structures are initialized only inside case blocks.
 */
int main(void) {
    int choice;
    
    while (1) {
        print_menu();
        
        if (scanf("%d", &choice) != 1) {
            // Clear input buffer on error
            while (getchar() != '\n');
            printf("Input error. Please try again.\n");
            continue;
        }
        
        // Clear input buffer after scanf
        while (getchar() != '\n');
        
        switch (choice) {
            case 1:
                LogicMath();
                break;
                
            case 2:
                HashSet();
                break;
                
            case 3:
                variety();
                break;
                
            case 4:
                MapHash();
                break;
                
            case 5:
                forks();
                break;
                
            case 6:
                HashMapTest();
                break;
                
            case 7:
                LFUCacheTests();
                break;
                
            /*case 8:
                printf("\n--- Task 6 (Main) ---\n");
                run_task_6_main();
                break;
            */    
            case 0:
                printf("Exiting program.\n");
                return 0;
                
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }
    
    return 0;
}
