#ifndef INPUT_SOURCE_H
#define INPUT_SOURCE_H

class InputSource {
	public:
		virtual void onListenerChanged() = 0;
		virtual ~InputSource() = default;
};

#endif
