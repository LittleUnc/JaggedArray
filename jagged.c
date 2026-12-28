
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
     int slotCounter = 0;
     // packed version
    if (jagged != NULL && jagged->bins != NULL) {
        // 64bit pointer = 
        entry_t * currentNode = jagged->bins[bin];
        while (currentNode != NULL || currentNode->next != NULL ) {
            currentNode = currentNode -> next;
            slotCounter++;
        }
    } else {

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
            success = 0;
            return currentNode->value;
        } else {
            success = -1;
            return 0;
        }
      // if the jagged array or bin are null, return -1 
    } else {
        success = -1;
        printf("The given jagged array or specificied bin are null");
        return 0;
    }
}

// Add an element to the bin. Return 0 is the element was
// added, or -1 if the representation is packed
int jagged_add(jagged_t* jagged, int bin, int element) {
    // disregar if the array is packed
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
        // then  check that the current bin has elements, if not, simply add the node
        // if it does, walk to the next null slot 
        if (jagged->bins[bin] == NULL) {
            // createb a new node, assign the value to it and it's next to null
            entry_t * currentNode = { element, NULL};
            
        }
    }


    
}

// Remove the element from the given bin and slot. Return 0 on success,
// or -1 if the representation was packed or element not found.
int jagged_remove(jagged_t* jagged, int bin, int slot) {
    return -1;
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

} 
