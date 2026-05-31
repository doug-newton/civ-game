#ifndef MESSAGE_QUEUE_H
#define MESSAGE_QUEUE_H

#include <vector>
#include "Message.h"

class MessageQueue {

	public:
		MessageQueue();

		void addMessage(Message);
		void clear();

	private:
		std::vector<Message> messages;
};

#endif
