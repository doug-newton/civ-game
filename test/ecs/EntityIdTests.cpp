#include <gtest/gtest.h>

#include "ecs/EntityId.h"

TEST(EntityIdTests, default_id_is_blank) {
	ecs::EntityId id;
	EXPECT_TRUE(id.isBlank());
}
