#include <stdio.h>
#include <stdlib.h>
#include "../api/PetAPI.h"

void printPetById(apiClient_t *, long);

int main() {
    apiClient_t *apiClient = apiClient_create();
    printf("Petstore API client initialized\n");

    long pet_id = 88888888;
    list_t *photo_urls = list_createList();
    list_t *tags = list_createList();
    category_t *null_category = category_create(NULL, NULL);
    swagger_petstore_findPetsByStatus_status_e pet_status = swagger_petstore_findPetsByStatus_STATUS_available;
    
    pet_t *dog = pet_create(&pet_id, null_category, "Barko", photo_urls, tags, pet_status);
    printf("Pet Created Successfully!\n");
    
    PetAPI_addPet(apiClient, dog);
    printf("Pet add complete\n");
    printf("Add Pet HTTP Code: %ld\n", apiClient->response_code);
    
    printPetById(apiClient, pet_id);

    dog->name = "Spot";
    PetAPI_updatePet(apiClient, dog);

    printPetById(apiClient, pet_id);

    PetAPI_deletePet(apiClient, 88888888, NULL);
    printf("Pet delete complete\n");
    printf("Delete Pet HTTP Code: %ld\n", apiClient->response_code);

    //Cleanup
    dog->name = NULL;
    
    pet_free(dog);
    
    apiClient_free(apiClient);
    printf("Resources Freed Successfully!\n");
    
    return 0;
}

void printPetById(apiClient_t *apiClient, long pet_id){
    pet_t *pet = PetAPI_getPetById(apiClient, pet_id);
    printf("API query complete\n");
    printf("Query Pet HTTP Code: %ld\n", apiClient->response_code);
    
    if (pet){
        printf("Pet: %s\n", pet->name);
        pet_free(pet);
    }
    else{ printf("No Entry\n");}
    return;
}


    
