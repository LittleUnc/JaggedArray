
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "jagged.h"

// Initialize a jagged array object with the given number of bins.
// The array is initially unpacked.
void jagged_init(jagged_t* jagged, int bins) {
    jagged->size = 0;
    jagged->number_of_bins = bins;
    jagged->packed_values = NULL;
    jagged->offsets = NULL;
    jagged->bins = calloc(bins,sizeof(entry_t*));
}

void jagged_free(jagged_t* jagged) {
}

// Return the number of elements in the jagged array
int jagged_size(jagged_t* jagged) {
    return jagged->size;
}

// Return the number of bins
int jagged_bins(jagged_t* jagged) {
    return jagged->number_of_bins;
}

// Return the number of slots in the given bin
// so each bin is a slot in the jagged array, which is a pointer to a linked list
// with entry  at it's head: jagged*(0xc12) -> 0xc12 = bin(0x000) -> 0x000 = entry*( 0112) ->
// 0112 = {entry_t}: int value = 4, entry_t next(0x113)
// so how do i get the number of entrie's in each slot? by traversing until there is a null
int jagged_slots(jagged_t* jagged, int bin) {
     // so i need to somehow walk through throuch each entry of a bin
     // bin guard.
     if (bin < 0 && bin >= jagged->number_of_bins ) {
        printf("Invalid Number of Bins");
        return 0;
     }
     int slotCounter = 0;
     // unpacked version
    if (jagged != NULL && jagged->bins != NULL) {
        // 64bit pointer = 
        entry_t * currentNode = jagged->bins[bin];
        while (currentNode != NULL || currentNode->next != NULL ) {
            currentNode = currentNode -> next;
            slotCounter++;
        }
      // packed version: Use the offsets to find the number of entries in each slot
    } else {
        entry_t * startNode = jagged -> offsets[bin];
        entry_t * endNode;
        if (bin < jagged->number_of_bins - 1) {
            endNode = jagged->offsets[bin + 1];
        } else {
            endNode = jagged->size;
        }
        return endNode - startNode;   


    }

    return slotCounter;
}

// Return the element stored at the given bin and slot number.
// Success is set to 0 if the element was found, or -1 otherwise.
// If success is -1, 0 is returned.
int jagged_element(jagged_t* jagged, int bin, int slot, int* success) {
    // first check: only continue if the jagged array or bin are not null.
    if (jagged != NULL && (jagged->bins[bin]) != NULL) {
        entry_t * currentNode = jagged->bins[bin];
        int slotTracker = 0;
        // traverse the bin until the target slot is reached, then return element
        for (slotTracker; slotTracker < slot; slotTracker++) {
            currentNode = currentNode->next;
        }
        // after reaching target slot, evalue whether or not an element is there
        if (currentNode->value != NULL) {
            *success = 0;
            return currentNode->value;
        } else {
            *success = -1;
            return 0;
        }
      // if the jagged array or bin are null, return -1 
    } else {
        success = -1;
        printf("The given jagged array or specificied bin are null");
        return 0;
    }
}

// Add an element to the bin. Return 0 if the element was
// added, or -1 if the representation is packed
int jagged_add(jagged_t* jagged, int bin, int element) {
    // disregard if the array is packed
    if (jagged_pack(jagged) == -1) {
        return -1;
    }
    // uninitialized jagged array
    if (jagged == NULL) {
        printf("This jagged array has not been initialized ");
        return -1;
    } 
    // if the jagged array is valid, check to see if the bin number is valid before continuing 
    if (bin >= 0 && bin < jagged->number_of_bins) {
        printf("Invalid Bin Number");
        return - 1;
    }
        // then  check that the current bin has elements, if not, simply add the node
        // if it does, walk to the next unoccupied slot 
        entry_t * newNode = malloc(sizeof(entry_t));
        newNode->value = element;
        newNode -> next = NULL;
        if (jagged->bins[bin] == NULL) {
            // create a new node, assign the value to it and it's next field to null
            jagged->bins[bin] = newNode;
            return 0;


        } else {
            entry_t * currentNode = jagged->bins[bin];
            while (currentNode->next != NULL) {
                currentNode = currentNode->next;
            }
            currentNode->next = newNode;
        }
        jagged->size++;
        return 0;
    }

// Remove the element from the given bin and slot. Return 0 on success,
// or -1 if the representation was packed or element not found.
int jagged_remove(jagged_t* jagged, int bin, int slot) {
    if (jagged_pack(jagged) == -1) {
        return -1;
    }
    //checking to see that the jagged array is not null, there is a valid bin / slot number
    if (jagged == NULL || bin > jagged->number_of_bins || bin < 0) {
        printf("This jagged array has not being initialized, or the given bin number is erroneous");
        return -1;
    } else if (slot > jagged_slots(jagged, bin) || slot < 0) {
        printf("The given slot number %d is invalid for this given bin", slot);
        return -1;
    } else if (jagged->bins[bin] == NULL) {
        printf("The given bin %d is empty, there is nothing to remove", bin);
        return -1;
    }
    //implementation for removing element if the array s valid, unpacked, with valid bin and slot numbers
    entry_t * currentNode = jagged->bins[bin];
     entry_t * previousNode = NULL;
    int slotTracker = 0;
   
    //bin traversal until target slot is reached ---> remove element
    for (slotTracker; slotTracker < slot; slotTracker++) {
        previousNode = currentNode;
        currentNode = currentNode->next;
    }
    // target slot reached, here we remvove element, it's allocated memory, relink pointers of previous and next nodes
    free(currentNode);
    // CASE: if the target slot is the first slot in the bin, we relink to the next node, else 
    if (previousNode == NULL) {
        jagged->bins[bin] = currentNode->next;
    } else {
        previousNode->next = NULL;
    }
    return 0;
    //how i relink the 
}

// Unpack the jagged array. Return 0 if successful or -1 if the array is
// already unpacked.
int jagged_unpack(jagged_t* jagged) {
    return -1;
}

// Pack the jagged array. Return 0 if successful or -1 if the array is already
// packed.
int jagged_pack(jagged_t* jagged) {

    return -1;
}

// Print a jagged array out. Useful for debugging
void jagged_print(jagged_t* jagged) {
    if 
} 
