#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "./generated-client/api/PetAPI.h"


// Hidden from Python; stays alive in C memory while the shared library is loaded
static apiClient_t* global_apiClient = NULL;

// Internal helper called at the top of every UI bridge function
static apiClient_t* get_api_client(void) {
    if (global_apiClient == NULL) {
        global_apiClient = apiClient_create();

        // Point basePath to running OpenAPI server
        free(global_apiClient->basePath);
        global_apiClient->basePath = strdup("http://localhost:8080/v2");

    }
    return global_apiClient;
}

// Exported cleanup function to call when Tkinter closes
void shutdown_api_client(void) {
    if (global_apiClient != NULL) {
        apiClient_free(global_apiClient);
        global_apiClient = NULL;
    }
}

// Returns a single heap-allocated JSON array string (e.g., "[{...},{...}]")
char* get_pets_json_array_ui(const char* statusArr[], int count) {
    apiClient_t* client = get_api_client();
    if (client == NULL) {
        fprintf(stderr, "Failed to create API client\n");
        return NULL;
    }

    list_t *statuses = list_createList();

    // Generate a list_t from the status array
    for (int i = 0; i < count; i++) {
        const char* status = statusArr[i];
        if (strcmp(status, "NULL") != 0 && strcmp(status, "available") != 0 &&
            strcmp(status, "pending") != 0 && strcmp(status, "sold") != 0) {
            clear_and_free_string_list(statuses);
        return NULL;
            }
            list_addElement(statuses, strdup(status));
    }

    list_t* pets = NULL;
    if (statuses != NULL && statuses->count > 0) {
        pets = PetAPI_findPetsByStatus(client, statuses);
    }
    clear_and_free_string_list(statuses);

    // Return an empty JSON array "[]" if no pets were found
    if (pets == NULL || pets->count == 0) {
        if (pets != NULL) clear_and_free_string_list(pets);
        return strdup("[]");
    }

    // Calculate total buffer size needed: '[' + items + commas + ']' + '\0'
    size_t total_len = 3; // '[' + ']' + '\0'
    listEntry_t *entry = NULL;
    list_ForEach(entry, pets) {
        total_len += strlen((char*)entry->data) + 1; // +1 for comma
    }

    // Build the single JSON array string
    char* json_array = malloc(total_len);
    if (!json_array) {
        clear_and_free_string_list(pets);
        return NULL;
    }

    strcpy(json_array, "[");
    bool first = true;

    list_ForEach(entry, pets) {
        if (!first) {
            strcat(json_array, ",");
        }
        strcat(json_array, (char*)entry->data);
        first = false;
    }
    strcat(json_array, "]");

    clear_and_free_string_list(pets);
    return json_array;
}

// Simple cleanup function for the single string
void free_json_string(char* str) {
    if (str) {
        free(str);
    }
}

bool add_pet_ui(const char* name, const char* status) {

    apiClient_t* client = get_api_client();
    if (client == NULL) {
        fprintf(stderr, "Failed to create API client\n");
        return false;
    }

    cJSON *pet_json = cJSON_CreateObject();
    cJSON_AddStringToObject(pet_json, "name", name);
    cJSON_AddStringToObject(pet_json, "status", status);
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


    PetAPI_addPet(client, pet);
    printf("Pet add complete with name: %s\n", name);
    printf("Add Pet HTTP Code: %ld\n", client->response_code);

    pet_free(pet);
    pet = NULL;

    return true;
}

bool update_pet_ui(long pet_id, const char* name, const char* status) {
    apiClient_t* client = get_api_client();
    if (!client) {
        return false;
    }

    // OpenAPI signature: PetAPI_updatePetWithForm(apiClient_t *apiClient, long petId, char *name, char *status)
    PetAPI_updatePetWithForm(client, pet_id, (char*)name, (char*)status);

    if (client->response_code == 200) {
        printf("Updated pet %ld to name: %s and status: %s\n", pet_id, name, status);
        return true;
    }

    fprintf(stderr, "Failed to update pet %ld. HTTP Code: %ld\n", pet_id, client->response_code);
    return false;
}

bool delete_pet_ui(long pet_id) {
    apiClient_t* client = get_api_client();
    if (!client) {
        return false;
    }

    PetAPI_deletePet(client, pet_id, NULL);
    printf("Pet delete complete\n");

    // HTTP 200 (OK) or 204 (No Content) indicates successful deletion
    if (client->response_code == 200 || client->response_code == 204) {
        return true;
    }

    fprintf(stderr, "Failed to delete pet %ld. HTTP Code: %ld\n", pet_id, client->response_code);
    return false;
}
