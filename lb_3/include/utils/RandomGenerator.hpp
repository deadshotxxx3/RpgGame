#ifndef ROBOT_GAME_UTILS_RANDOM_GENERATOR_HPP_
#define ROBOT_GAME_UTILS_RANDOM_GENERATOR_HPP_

#include <random>

class RandomGenerator {
public:
	RandomGenerator() : engine_(std::random_device{}()) {}

	int nextInt(int min, int max) {
		std::uniform_int_distribution<int> distribution(min, max);
		return distribution(engine_);
	}

private:
	std::mt19937 engine_;
};

#endif
