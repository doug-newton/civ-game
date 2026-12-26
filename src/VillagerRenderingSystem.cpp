#include "VillagerRenderingSystem.h"
#include "ResourceProvider.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <cstddef>

VillagerRenderingSystem::VillagerRenderingSystem(VillagerPool& villagerPool, World& world, const Camera& camera)
	:
		villagerPool(villagerPool),
		world(world),
		camera(camera)
{
}

void VillagerRenderingSystem::frameUpdate(float delta) {
	int frameStep = 0;

	frameTick += delta;

	while (frameTick >= frameTickRate) {
		frameTick -= frameTickRate;
		frameStep ++;
	}

	for (std::size_t i = 0; i < world.sprites.size(); ++ i) {
		AnimatedSprite *sprite = world.sprites.componentAt(i);
		sprite->frame += frameStep;
		sprite->frame %= 8;
	}
}

void VillagerRenderingSystem::render() {
	if (!isInit) {
		init();
	}

	std::size_t num_sprites = world.sprites.size();

	std::vector<VillagerInstanceData> buffer;

	buffer.reserve(num_sprites);

	for (std::size_t i = 0; i < num_sprites; ++ i) {
		AnimatedSprite *sprite = world.sprites.componentAt(i);

		ecs::EntityId owner = world.sprites.ownerAt(i);
		Transform *transform = world.transforms.get(owner);

		if (transform == nullptr) {
			continue;
		}

		GLuint sprite_index =
			sprite->animation * 128
			+ sprite->direction * 8
			+ sprite->frame;

		buffer.push_back({
			transform->position.x,
			transform->position.y,
			transform->size.x,
			transform->size.y,
			sprite_index
		});
	}

	glBindBuffer(GL_ARRAY_BUFFER, instanceBufferID);
	glBufferSubData(GL_ARRAY_BUFFER, 0, buffer.size() * sizeof(VillagerInstanceData), buffer.data());

	shader->bind();
	shader->setUniform("projection", camera.getProjectionMatrix());
	shader->setUniform("view", camera.createViewMatrix());
	shader->setUniformTexture("textureUnit", spritesheet->getID());

	spritesheetVao.bind();
	spritesheetVao.drawElementsInstanced(buffer.size());
}

void VillagerRenderingSystem::init() {
	shader = ResourceProvider::getShaderManager().getShader("villager");
	glm::mat4 model(1.0f);

	shader->bind();
	shader->setUniform("model", model);

	spritesheet = ResourceProvider::getTextureManager().loadFromFile("spritesheet");
	spritesheetID = spritesheet->getID();

	spritesheetVao = createSpritesheetVao();

	isInit = true;
}

Vao VillagerRenderingSystem::createSpritesheetVao() {
	GLuint vaoID;
	glGenVertexArrays(1, &vaoID);
	glBindVertexArray(vaoID);

	GLfloat vertices[] = {
		-0.5f, -0.5f, 0.0f, 0.0f,
		 0.5f, -0.5f, 1.0f, 0.0f,
		 0.5f,  0.5f, 1.0f, 1.0f,
		-0.5f,  0.5f, 0.0f, 1.0f,
	};

	GLuint vboID;

	glGenBuffers(1, &vboID);
	glBindBuffer(GL_ARRAY_BUFFER, vboID);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	//	positions
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), (GLvoid*)0);
	glEnableVertexAttribArray(0);

	//	uv coords
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), (GLvoid*)(2*sizeof(GLfloat)));
	glEnableVertexAttribArray(1);

	GLuint elements[] = {
		0, 1, 2,
		2, 3, 0
	};

	GLuint eboID;
	glGenBuffers(1, &eboID);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, eboID);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(elements), elements, GL_STATIC_DRAW);

	int maxVillagers = 500;

	glGenBuffers(1, &instanceBufferID);
	glBindBuffer(GL_ARRAY_BUFFER, instanceBufferID);
	glBufferData(GL_ARRAY_BUFFER, maxVillagers * sizeof(VillagerInstanceData), nullptr, GL_STREAM_DRAW);

	//	x, y, w, h
	glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(VillagerInstanceData), (GLvoid*)0);
	glVertexAttribDivisor(2, 1);
	glEnableVertexAttribArray(2);

	//	sprite_index
	//glVertexAttribPointer(3, 1, GL_UNSIGNED_INT, GL_FALSE, sizeof(VillagerInstanceData), (GLvoid*)(4*sizeof(GLfloat)));
	glVertexAttribIPointer(3, 1, GL_UNSIGNED_INT, sizeof(VillagerInstanceData), (GLvoid*)(4*sizeof(GLfloat)));
	glVertexAttribDivisor(3, 1);
	glEnableVertexAttribArray(3);

	glBindVertexArray(0);

	return {
		vaoID,
		sizeof(vertices)/sizeof(GLfloat),
		sizeof(elements)/sizeof(GLuint),
		{vboID, eboID, instanceBufferID}
	};
}
