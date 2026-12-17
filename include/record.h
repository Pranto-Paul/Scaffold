#ifndef RECORD_H
#define RECORD_H

#include "models.h"

int record_create(Application *app, int management_id);


int record_list(const Application *app, int management_id);

int record_find(const Application *app, int management_id, int record_id);

int record_update(Application *app, int management_id, int record_id);



int record_delete(Application *app, int management_id, int record_id);

#endif