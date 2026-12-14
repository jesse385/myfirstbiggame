#include "entityIdHolder.h"
#include <asserts.h>

std::uint64_t EntityIdHolder::getEntityIdAndIncrement()
{
	std::uint64_t id = idCounter;
	idCounter++;

	permaAssertComment(id < UINT64_MAX - 1, "Max Ids reached");

	return id;

}