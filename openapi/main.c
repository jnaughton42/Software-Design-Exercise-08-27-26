#include <stdio.h>
#include <stdlib.h>
#include "./generated-client/api/PetAPI.h"

void printPetById(apiClient_t *, long);

int main() {
    apiClient_t *apiClient = apiClient_create();
    printf("Petstore API client initialized\n");

    //long pet_id = 88888888;
    //list_t *photo_urls = list_createList();
    //list_t *tags = list_createList();

    //cJSON *category_json = cJSON_CreateObject();
    //cJSON_AddStringToObject(category_json, NULL, NULL);

    //category_t *null_category = category_parseFromJSON();
    //swagger_petstore_pet_STATUS_e pet_status = swagger_petstore_pet_STATUS_available;
    
    cJSON *pet_json = cJSON_CreateObject();
    cJSON_AddNumberToObject(pet_json, "id", 88888888);
    cJSON_AddStringToObject(pet_json, "name", "Barko");
    cJSON_AddStringToObject(pet_json, "status", "available");
    cJSON_AddArrayToObject(pet_json, "photoUrls");

    pet_t *dog = pet_parseFromJSON(pet_json);
    if (dog == NULL){
        fprintf(stderr, "Error: Pet Not Created Successfully\n");
        cJSON_Delete(pet_json);
        return EXIT_FAILURE;
    }
    printf("Pet Created Successfully!\n");
    cJSON_Delete(pet_json);

    
    PetAPI_addPet(apiClient, dog);
    printf("Pet add complete\n");
    printf("Add Pet HTTP Code: %ld\n", apiClient->response_code);
    
    printPetById(apiClient, *(dog->id));

    dog->name = "Spot";
    PetAPI_updatePet(apiClient, dog);

    printPetById(apiClient, *(dog->id));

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


    
