#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "./generated-client/api/PetAPI.h"

void printPetById(apiClient_t *, long);
bool findPetByID(apiClient_t *);
bool addNewPet(apiClient_t *);
bool updateExistingPet(apiClient_t *);
bool updateExistingPetForm(apiClient_t *);
bool findExistingPetsByStatus(apiClient_t *);
bool deleteExistingPet(apiClient_t *);

int main() {
    apiClient_t *apiClient = apiClient_create();

    if (!apiClient) {
        fprintf(stderr, "Failed to create API client\n");
        return EXIT_FAILURE;
    }

    // Point basePath to running OpenAPI server
    free(apiClient->basePath);
    apiClient->basePath = strdup("http://localhost:8080/v2");

    printf("Petstore API client initialized\n");

    //long pet_id = 88888888;
    //list_t *photo_urls = list_createList();
    //list_t *tags = list_createList();

    //cJSON *category_json = cJSON_CreateObject();
    //cJSON_AddStringToObject(category_json, NULL, NULL);

    //category_t *null_category = category_parseFromJSON();
    //swagger_petstore_pet_STATUS_e pet_status = swagger_petstore_pet_STATUS_available;

    bool continueLoop = true;
    while (continueLoop){
        int selection;

        printf("Select an option\n1 - Add a new pet\n2 - Update an existing pet\n3 - Update an existing pet with form data\n4 - Find pet by id\n5 - Find pets by status\n6 - Delete a pet\n7 - Exit\nSelection: ");
        selection = getchar();

        // Clear the remaining characters (including '\n') up to the end of the line
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }

        switch (selection){
            case '1':
                addNewPet(apiClient);
                break;
            case '2':
                updateExistingPet(apiClient);
                break;
            case '3':
                updateExistingPetForm(apiClient);
                break;
            case '4':
                findPetByID(apiClient);
                break;
            case '5':
                findExistingPetsByStatus(apiClient);
                break;
            case '6':
                deleteExistingPet(apiClient);
                break;
            case '7':
                continueLoop = false;
                break;
            default:
                printf("Invalid selection, please enter a number 1-7\n");
                break;
        }
    }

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
        printf("Status: %d (0 = NULL, 1 = available, 2 = pending, 3 = sold)\n", pet->status);
        pet_free(pet);
    }
    else{ printf("No Entry\n");}
    return;
}

bool findPetByID(apiClient_t *apiClient){
    char buffer[64];
    char *endptr;
    long id;

    printf("Enter pet's id: ");
    if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        // Convert string to base-10 integer
        id = strtol(buffer, &endptr, 10);

        // Check if a newline was captured
        char *newline = strchr(buffer, '\n');
        if (newline != NULL) {
            *newline = '\0'; // Normal case: strip the newline
        } else {
            // Input was too long, clear the remaining characters from stdin
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
                // discard extra characters
            }
        }

        // Check if valid digits were actually entered
        if (endptr == buffer || (*endptr != '\n' && *endptr != '\0')) {
            fprintf(stderr, "Error: Invalid number entered.\n");
            return false;
        }
    }
    else {
        fprintf(stderr, "Error: Pet Id Not Collected Successfully\n");
        return false;
    }

    pet_t *pet = PetAPI_getPetById(apiClient, id);
    printf("API query complete\n");
    printf("Query Pet HTTP Code: %ld\n", apiClient->response_code);

    if (pet){
        printf("Pet: %s\n", pet->name);
        printf("Status: %d (0 = NULL, 1 = available, 2 = pending, 3 = sold)\n", pet->status);
        pet_free(pet);
    }
    else{ printf("No Entry\n");}
    return true;
}

bool findExistingPetsByStatus(apiClient_t *apiClient){
    list_t *statuses = list_createList();
    bool continueLoop = true;

    while (continueLoop){
        char status[15];

        printf("Add status to search for or 'q' to stop adding statuses: ");
        if (fgets(status, sizeof(status), stdin) != NULL) {
            // Check if a newline was captured
            char *newline = strchr(status, '\n');
            if (newline != NULL) {
                *newline = '\0'; // Normal case: strip the newline
            } else {
                // Input was too long, clear the remaining characters from stdin
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF) {
                    // discard extra characters
                }
            }

            printf("Search status: %s\n", status);

            if (strcmp(status, "q") == 0){
                continueLoop = false;
                continue;
            }
        }
        else {
            fprintf(stderr, "Error: Status Not Collected Successfully\n");

            // Loop through the list and free each strdup'd string you added at line 183
            listEntry_t *entry = NULL;

            clear_and_free_string_list(statuses);
            statuses = NULL;
            return false;
        }

        if (strcmp(status, "NULL") != 0 && strcmp(status, "available") != 0 && strcmp(status, "pending") != 0 && strcmp(status, "sold") != 0){
            fprintf(stderr, "Error: Invalid Status - Valid Statuses: \"NULL\", \"available\", \"pending\", \"sold\"\n");

            clear_and_free_string_list(statuses);
            statuses = NULL;
            return false;
        }

        char *copy = strdup(status);

        list_addElement(statuses, copy);

        copy = NULL;
    }

    list_t* pets = NULL;

    // Print all statuses to search for
    printf("Statuses to search for: ");
    listEntry_t *entry = NULL;
    if (!(statuses == NULL || statuses->count == 0)){
        list_ForEach(entry, statuses) {
            printf("%s ", (char *)entry->data);
        }
        pets = PetAPI_findPetsByStatus(apiClient, statuses);
    }
    else{
        printf("\nNo statuses to search, returning");
    }

    printf("\n");

    printf("API query complete\n");
    printf("Query Pet HTTP Code: %d\n", apiClient->response_code);

    if (pets == NULL){
        printf("No pets found\n");
        clear_and_free_string_list(statuses);
        statuses = NULL;
        entry = NULL;
        return true;
    }

    // Print pets
    printf("Pets found:\n");
    entry = NULL;
    if (pets != NULL && pets->count > 0) {
        list_ForEach(entry, pets) {
            printf("%s\n", (char *)entry->data);
        }
    }
    printf("\n");

    entry = NULL;
    clear_and_free_string_list(statuses);
    statuses = NULL;

    if (pets != NULL) {
        clear_and_free_string_list(pets);
        pets = NULL;
    }

    return true;
}

bool addNewPet(apiClient_t *apiClient){
    char name[50];

    printf("Enter pet's name: ");
    if (fgets(name, sizeof(name), stdin) != NULL) {

        // Check if a newline was captured
        char *newline = strchr(name, '\n');
        if (newline != NULL) {
            *newline = '\0'; // Normal case: strip the newline
        } else {
            // Input was too long, clear the remaining characters from stdin
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
                // discard extra characters
            }
        }
    }
    else {
        fprintf(stderr, "Error: Pet Name Not Collected Successfully\n");
        return false;
    }

    cJSON *pet_json = cJSON_CreateObject();
    //cJSON_AddNumberToObject(pet_json, "id", 88888888);
    cJSON_AddStringToObject(pet_json, "name", name);
    cJSON_AddStringToObject(pet_json, "status", "available");
    cJSON_AddArrayToObject(pet_json, "photoUrls");

    pet_t *pet = pet_parseFromJSON(pet_json);
    if (pet == NULL){
        fprintf(stderr, "Error: Pet Not Created Successfully\n");
        cJSON_Delete(pet_json);
        return false;
    }
    printf("Pet Created Successfully!\n");
    cJSON_Delete(pet_json);
    pet_json = NULL;


    PetAPI_addPet(apiClient, pet);
    printf("Pet add complete with name: %s\n", name);
    printf("Add Pet HTTP Code: %ld\n", apiClient->response_code);

    pet_free(pet);
    pet = NULL;

    return true;
}

bool updateExistingPet(apiClient_t *apiClient){
    char name[50];
    char status[15];

    /*pet_t *pet = PetAPI_getPetById(apiClient, id);
    printf("API query complete\n");
    printf("Query Pet HTTP Code: %ld\n", apiClient->response_code);

    if (pet == NULL){
        fprintf(stderr, "Error: Pet with id '%d' Not Found\n", id);
        return false;
    }*/

    char buffer[64];
    char *endptr;
    long id;

    printf("Enter pet's id: ");
    if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        // Convert string to base-10 integer
        id = strtol(buffer, &endptr, 10);

        // Check if a newline was captured
        char *newline = strchr(buffer, '\n');
        if (newline != NULL) {
            *newline = '\0'; // Normal case: strip the newline
        } else {
            // Input was too long, clear the remaining characters from stdin
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
                // discard extra characters
            }
        }

        // Check if valid digits were actually entered
        if (endptr == buffer || (*endptr != '\n' && *endptr != '\0')) {
            fprintf(stderr, "Error: Invalid number entered.\n");
            return false;
        }
    }
    else {
        fprintf(stderr, "Error: Pet Id Not Collected Successfully\n");
        return false;
    }

    printf("Enter pet's new name: ");
    if (fgets(name, sizeof(name), stdin) != NULL) {

        // Check if a newline was captured
        char *newline = strchr(name, '\n');
        if (newline != NULL) {
            *newline = '\0'; // Normal case: strip the newline
        } else {
            // Input was too long, clear the remaining characters from stdin
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
                // discard extra characters
            }
        }

        // Check if the resulting string is empty
        if (strcmp(name, "") == 0) {
            snprintf(name, sizeof(name), "%s", "Unnamed");
        }

        printf("New name: %s\n", name);
    }
    else {
        fprintf(stderr, "Error: New Pet Name Not Collected Successfully\n");
        return false;
    }

    printf("Enter pet's new status: ");
    if (fgets(status, sizeof(status), stdin) != NULL) {
        // Check if a newline was captured
        char *newline = strchr(status, '\n');
        if (newline != NULL) {
            *newline = '\0'; // Normal case: strip the newline
        } else {
            // Input was too long, clear the remaining characters from stdin
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
                // discard extra characters
            }
        }
        printf("New status: %s\n", status);
    }
    else {
        fprintf(stderr, "Error: New Pet Status Not Collected Successfully\n");
        return false;
    }

    if (strcmp(status, "NULL") != 0 && strcmp(status, "available") != 0 && strcmp(status, "pending") != 0 && strcmp(status, "sold") != 0){
        fprintf(stderr, "Error: Invalid Status - Valid Statuses: \"NULL\", \"available\", \"pending\", \"sold\"\n");
        return false;
    }

    cJSON *pet_json = cJSON_CreateObject();
    cJSON_AddNumberToObject(pet_json, "id", id);
    cJSON_AddStringToObject(pet_json, "name", name);
    cJSON_AddStringToObject(pet_json, "status", status);
    cJSON_AddArrayToObject(pet_json, "photoUrls");

    pet_t *pet = pet_parseFromJSON(pet_json);
    if (pet == NULL){
        fprintf(stderr, "Error: Pet Object Not Created Successfully\n");
        cJSON_Delete(pet_json);
        pet_json = NULL;
        return false;
    }
    printf("Pet Object Created Successfully!\n");
    cJSON_Delete(pet_json);
    pet_json = NULL;

    PetAPI_updatePet(apiClient, pet);
    printf("Update Pet HTTP Code: %ld\n", apiClient->response_code);

    if (apiClient->response_code == 404){
        fprintf(stderr, "Error: Pet Update Unsuccessful\n");
    }
    else {
        printPetById(apiClient, *(pet->id));
    }

    pet_free(pet);
    pet = NULL;

    return true;
}

bool updateExistingPetForm(apiClient_t *apiClient){
    char name[50];
    char status[15];

    char buffer[64];
    char *endptr;
    long id;

    printf("Enter pet's id: ");
    if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        // Convert string to base-10 integer
        id = strtol(buffer, &endptr, 10);

        // Check if a newline was captured
        char *newline = strchr(buffer, '\n');
        if (newline != NULL) {
            *newline = '\0'; // Normal case: strip the newline
        } else {
            // Input was too long, clear the remaining characters from stdin
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
                // discard extra characters
            }
        }

        // Check if valid digits were actually entered
        if (endptr == buffer || (*endptr != '\n' && *endptr != '\0')) {
            fprintf(stderr, "Error: Invalid number entered.\n");
            return false;
        }
    }
    else {
        fprintf(stderr, "Error: Pet Id Not Collected Successfully\n");
        return false;
    }

    printf("Enter pet's new name or nothing to leave it unchanged: ");
    if (fgets(name, sizeof(name), stdin) != NULL) {

        // Check if a newline was captured
        char *newline = strchr(name, '\n');
        if (newline != NULL) {
            *newline = '\0'; // Normal case: strip the newline
        } else {
            // Input was too long, clear the remaining characters from stdin
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
                // discard extra characters
            }
        }

        printf("New name: %s\n", name);
    }
    else {
        fprintf(stderr, "Error: New Pet Name Not Collected Successfully\n");
        return false;
    }

    printf("Enter pet's new status or nothing to leave it unchanged: ");
    if (fgets(status, sizeof(status), stdin) != NULL) {

        // Check if a newline was captured
        char *newline = strchr(status, '\n');
        if (newline != NULL) {
            *newline = '\0'; // Normal case: strip the newline
        } else {
            // Input was too long, clear the remaining characters from stdin
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
                // discard extra characters
            }
        }

        printf("New status: %s\n", status);
    }
    else {
        fprintf(stderr, "Error: New Pet Status Not Collected Successfully\n");
        return false;
    }

    if (strcmp(status, "NULL") != 0 && strcmp(status, "available") != 0 && strcmp(status, "pending") != 0 && strcmp(status, "sold") != 0 && strcmp(status, "") != 0){
        fprintf(stderr, "Error: Invalid Status - Valid Statuses: \"NULL\", \"available\", \"pending\", \"sold\"\n");
        return false;
    }

    if (strcmp(name, "") == 0 && strcmp(status, "") == 0) {
        PetAPI_updatePetWithForm(apiClient, id, NULL, NULL);
    }
    else if (strcmp(name, "") == 0){
        PetAPI_updatePetWithForm(apiClient, id, NULL, status);
    }
    else if (strcmp(status, "") == 0){
        PetAPI_updatePetWithForm(apiClient, id, name, NULL);
    }
    else{
        PetAPI_updatePetWithForm(apiClient, id, name, status);
    }

    printf("Update Pet HTTP Code: %ld\n", apiClient->response_code);

    if (apiClient->response_code == 404){
        fprintf(stderr, "Error: Pet Update Unsuccessful\n");
    }
    else {
        printPetById(apiClient, id);
    }

    return true;
}

bool deleteExistingPet(apiClient_t *apiClient){
    char buffer[64];
    char *endptr;
    long id;

    printf("Enter pet's id: ");
    if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        // Convert string to base-10 integer
        id = strtol(buffer, &endptr, 10);

        // Check if a newline was captured
        char *newline = strchr(buffer, '\n');
        if (newline != NULL) {
            *newline = '\0'; // Normal case: strip the newline
        } else {
            // Input was too long, clear the remaining characters from stdin
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
                // discard extra characters
            }
        }

        // Check if valid digits were actually entered
        if (endptr == buffer || (*endptr != '\n' && *endptr != '\0')) {
            fprintf(stderr, "Error: Invalid number entered.\n");
            return false;
        }
    }
    else {
        fprintf(stderr, "Error: Pet Id Not Collected Successfully\n");
        return false;
    }

    PetAPI_deletePet(apiClient, id, NULL);
    printf("Pet delete complete\n");
    printf("Delete Pet HTTP Code: %ld\n", apiClient->response_code);
    if (apiClient->response_code == 404){
        fprintf(stderr, "Error: Pet Delete Unsuccessful\n");
        return false;
    }

    return true;
}
