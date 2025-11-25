#include "Spot.h"

using namespace spot;

//Spot::Spot(unsigned int nr, float cutoff) : Light(nr) {
	//per ora setto un valore base, in future da valutare eccezioni
	//this->cutoff = cutoffChecker(cutoff);
//}

//Spot::~Spot() {}
	//do something


float Spot::cutoffChecker(float cutoff) {
	if (cutoff >= 0 && cutoff <= 90)
		return cutoff;
	else
		return 0;
}

void Spot::setCutoff(float cutoff) {
	this->cutoff = cutoffChecker(cutoff);
}

float Spot::getCutoff() {
	return this->cutoff;
}

void Spot::render(const glm::mat4& worldMatrix) const {
	Node::render(worldMatrix);
	//implementazione della luce spot
}