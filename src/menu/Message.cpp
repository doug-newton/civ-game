#include "MessageQueue.h"

MessageQueue::MessageQueue() :
	messages()
{
}

void MessageQueue::addMessage(Message message) {
	messages.push_back(message);
}

void MessageQueue::clear() {
	messages.clear();
}
