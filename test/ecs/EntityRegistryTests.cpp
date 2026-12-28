#include <gtest/gtest.h>

#include "ecs/EntityId.h"
#include "ecs/EntityRegistry.h"

TEST(EntityRegistryTests, default_id_is_dead) {
	ecs::EntityRegistry registry(1);
	ecs::EntityId id;

	EXPECT_FALSE(registry.isAlive(id));
}

TEST(EntityRegistryTests, created_id_is_alive) {
	ecs::EntityRegistry registry(1);
	ecs::EntityId id = registry.create();

	EXPECT_TRUE(registry.isAlive(id));
}

TEST(EntityRegistryTests, destroyed_id_is_dead) {
	ecs::EntityRegistry registry(1);

	ecs::EntityId id = registry.create();
	registry.destroy(id);

	EXPECT_FALSE(registry.isAlive(id));
}

TEST(EntityRegistryTests, ids_after_max_are_blank) {
	ecs::EntityRegistry registry(2);

	ecs::EntityId id_1 = registry.create();
	ecs::EntityId id_2 = registry.create();
	ecs::EntityId id_3 = registry.create();

	EXPECT_TRUE(registry.isAlive(id_1));
	EXPECT_TRUE(registry.isAlive(id_2));
	EXPECT_TRUE(id_3.isBlank());
}

TEST(EntityRegistryTests, ids_are_recycled_and_alive) {
	ecs::EntityRegistry registry(4);

	registry.create();
	registry.create();
	ecs::EntityId id_3 = registry.create();
	registry.create();

	registry.destroy(id_3);
	ecs::EntityId id_5 = registry.create();

	EXPECT_EQ(id_3.index, id_5.index);

	EXPECT_FALSE(registry.isAlive(id_3));
	EXPECT_TRUE(registry.isAlive(id_5));
}

TEST(EntityRegistryTests, double_destroy_frees_once) {
	ecs::EntityRegistry registry(1);

	ecs::EntityId old_id = registry.create();
	registry.destroy(old_id);
	registry.destroy(old_id);

	ecs::EntityId new_id = registry.create();
	ecs::EntityId extra_id = registry.create();

	EXPECT_TRUE(registry.isAlive(new_id));
	EXPECT_TRUE(extra_id.isBlank());
}

TEST(EntityRegistryTests, destroying_stale_cannot_destroy_new) {
	ecs::EntityRegistry registry(1);

	ecs::EntityId stale_id = registry.create();
	registry.destroy(stale_id);

	ecs::EntityId new_id = registry.create();
	registry.destroy(stale_id);

	EXPECT_TRUE(registry.isAlive(new_id));
}
