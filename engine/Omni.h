#ifndef OMNI_H
#define OMNI_H

#include "Light.h"

namespace omni
{
	class Omni : public light::Light {
	public:
		Omni(unsigned int nr) : Light(nr) {};
		~Omni() = default;
	};
}

#endif
