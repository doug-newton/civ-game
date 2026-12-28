#include <gtest/gtest.h>

#include "ecs/EntityId.h"
#include "ecs/EntityRegistry.h"
#include "ecs/ComponentStore.h"

TEST(ComponentStoreTests, adding_works) {
	ecs::EntityRegistry registry(1);
	ecs::ComponentStore<int> store(1);
	
	ecs::EntityId id = registry.create();
	store.add(id, 123);

	EXPECT_TRUE(store.has(id));
	int *component = store.get(id);
	ASSERT_NE(component, nullptr);
	EXPECT_EQ(*component, 123);
}

TEST(ComponentStoreTests, cannot_add_for_blank_id) {
	ecs::EntityRegistry registry(2);
	ecs::ComponentStore<int> store(2);

	ecs::EntityId real_id = registry.create();
	store.add(real_id, 123);

	ecs::EntityId blank_id;
	store.add(blank_id, 456);

	EXPECT_TRUE(store.has(real_id));
	int *component = store.get(real_id);
	ASSERT_NE(component, nullptr);
	EXPECT_EQ(*component, 123);

	EXPECT_FALSE(store.has(blank_id));
	EXPECT_EQ(store.get(blank_id), nullptr);
}

TEST(ComponentStoreTests, new_id_replaces_stale_component) {
	ecs::EntityRegistry registry(1);
	ecs::ComponentStore<int> store(1);

	ecs::EntityId stale_id = registry.create();
	store.add(stale_id, 123);
	registry.destroy(stale_id);

	ecs::EntityId new_id = registry.create();
	store.add(new_id, 456);

	EXPECT_FALSE(store.has(stale_id));
	EXPECT_EQ(store.get(stale_id), nullptr);

	EXPECT_TRUE(store.has(new_id));
	int *component = store.get(new_id);
	ASSERT_NE(component, nullptr);
	EXPECT_EQ(*component, 456);
}

TEST(ComponentStoreTests, adding_twice_keeps_first) {
	ecs::EntityRegistry registry(2);
	ecs::ComponentStore<int> store(2);

	ecs::EntityId id = registry.create();

	store.add(id, 123);
	store.add(id, 456);

	int *component = store.get(id);
	ASSERT_NE(component, nullptr);
	EXPECT_EQ(*component, 123);
}

TEST(ComponentStoreTests, removing_works) {
	ecs::EntityRegistry registry(1);
	ecs::ComponentStore<int> store(1);

	ecs::EntityId id = registry.create();

	store.add(id, 123);
	store.remove(id);

	EXPECT_FALSE(store.has(id));
	EXPECT_EQ(store.get(id), nullptr);
}

TEST(ComponentStoreTests, removing_from_middle_retains_others) {
	ecs::EntityRegistry registry(3);
	ecs::ComponentStore<int> store(3);

	ecs::EntityId id_1 = registry.create();
	ecs::EntityId id_2 = registry.create();
	ecs::EntityId id_3 = registry.create();

	store.add(id_1, 1);
	store.add(id_2, 2);
	store.add(id_3, 3);

	store.remove(id_2);

	EXPECT_TRUE(store.has(id_1));
	int *component_1 = store.get(id_1);
	ASSERT_NE(component_1, nullptr);
	EXPECT_EQ(*component_1, 1);

	EXPECT_FALSE(store.has(id_2));
	EXPECT_EQ(store.get(id_2), nullptr);

	EXPECT_TRUE(store.has(id_3));
	int *component_3 = store.get(id_3);
	ASSERT_NE(component_3, nullptr);
	EXPECT_EQ(*component_3, 3);
}

TEST(ComponentStoreTests, removing_stale_keeps_new) {
	ecs::EntityRegistry registry(1);
	ecs::ComponentStore<int> store(1);

	ecs::EntityId stale_id = registry.create();
	registry.destroy(stale_id);

	ecs::EntityId new_id = registry.create();
	store.add(new_id, 123);

	store.remove(stale_id);

	EXPECT_TRUE(store.has(new_id));
	int *component = store.get(new_id);
	ASSERT_NE(component, nullptr);
	EXPECT_EQ(*component, 123);
}

TEST(ComponentStoreTests, adding_after_removing_works) {
	ecs::EntityRegistry registry(2);
	ecs::ComponentStore<int> store(2);

	ecs::EntityId id_1 = registry.create();
	store.add(id_1, 1);
	store.remove(id_1);

	ecs::EntityId id_2 = registry.create();
	store.add(id_2, 2);

	EXPECT_TRUE(store.has(id_2));
	int *component = store.get(id_2);
	ASSERT_NE(component, nullptr);
	EXPECT_EQ(*component, 2);
}

TEST(ComponentStoreTests, blank_id_doesnt_have_anything) {
	ecs::EntityRegistry registry(1);
	ecs::ComponentStore<int> store(1);

	ecs::EntityId normal_id = registry.create();
	store.add(normal_id, 123);

	ecs::EntityId blank_id;

	EXPECT_FALSE(store.has(blank_id));
}

TEST(ComponentStoreTests, recycled_id_doesnt_get_old_components) {
	ecs::EntityRegistry registry(1);
	ecs::ComponentStore<int> store(1);

	ecs::EntityId old_id = registry.create();
	store.add(old_id, 123);
	registry.destroy(old_id);
	ecs::EntityId new_id = registry.create();

	EXPECT_FALSE(store.has(new_id));
	EXPECT_EQ(store.get(new_id), nullptr);
}
