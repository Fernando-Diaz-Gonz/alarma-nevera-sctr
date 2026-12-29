#include "door.h"
#include "alarm_config.h"

_Static_assert(DOOR_OPEN_MV < DOOR_CLOSED_MV, "Umbrales de la puerta invertidos");

bool door_is_open(int32_t sensor_mv, bool was_open)
{
	if (sensor_mv >= DOOR_CLOSED_MV) {
		return false;
	}
	if (sensor_mv <= DOOR_OPEN_MV) {
		return true;
	}
	return was_open;
}
