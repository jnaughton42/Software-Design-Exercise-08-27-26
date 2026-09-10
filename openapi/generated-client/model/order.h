/*
 * order.h
 *
 * 
 */

#ifndef _order_H_
#define _order_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

typedef struct order_t order_t;


// Enum STATUS for order

typedef enum  { swagger_petstore_order_STATUS_NULL = 0, swagger_petstore_order_STATUS_placed, swagger_petstore_order_STATUS_approved, swagger_petstore_order_STATUS_delivered } swagger_petstore_order_STATUS_e;

char* order_status_ToString(swagger_petstore_order_STATUS_e status);

swagger_petstore_order_STATUS_e order_status_FromString(char* status);



typedef struct order_t {
    long *id; //numeric
    long *pet_id; //numeric
    int *quantity; //numeric
    char *ship_date; //date time
    swagger_petstore_order_STATUS_e status; //enum
    int *complete; //boolean

    int _library_owned; // Is the library responsible for freeing this object?
} order_t;

__attribute__((deprecated)) order_t *order_create(
    long *id,
    long *pet_id,
    int *quantity,
    char *ship_date,
    swagger_petstore_order_STATUS_e status,
    int *complete
);

void order_free(order_t *order);

order_t *order_parseFromJSON(cJSON *orderJSON);

cJSON *order_convertToJSON(order_t *order);

#endif /* _order_H_ */

