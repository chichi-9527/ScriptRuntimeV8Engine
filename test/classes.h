#pragma once

#include <cmath>
#include <iostream>

class Vector3
{
public:
	double X = 0.0, Y = 0.0, Z = 0.0;
	Vector3() = default;
	Vector3(double x, double y, double z)
		: X(x), Y(y), Z(z)
	{}
	void Normalize()
	{
		double len = std::sqrt(X * X + Y * Y + Z * Z);
		if (len > 0)
		{
			X /= len;
			Y /= len;
			Z /= len;
		}
	}
	void Print() const
	{
		std::cout << "C++ Vector3: (" << X << ", " << Y << ", " << Z << ")\n";
	}

};