#include <stdio.h>
#include <stdlib.h>

int calculate_speed(int current_temp, int max_temp, int min_temp,
                    int max_speed, int min_speed);

static void check_speed(const char *name, int actual, int expected)
{
	if (actual != expected) {
		fprintf(stderr, "%s: expected %d, got %d\n", name, expected, actual);
		exit(EXIT_FAILURE);
	}
}

int main(void)
{
#ifdef FANCONTROL_EXPECT_INVERTED
	check_speed("below minimum", calculate_speed(44, 125, 45, 255, 35), 255);
	check_speed("at minimum", calculate_speed(45, 125, 45, 255, 35), 220);
	check_speed("midpoint", calculate_speed(85, 125, 45, 255, 35), 110);
	check_speed("at maximum", calculate_speed(125, 125, 45, 255, 35), 0);
	check_speed("above maximum", calculate_speed(130, 125, 45, 255, 35), 0);
	check_speed("invalid range", calculate_speed(85, 45, 45, 255, 35), 255);
#else
	check_speed("below minimum", calculate_speed(44, 125, 45, 255, 35), 0);
	check_speed("at minimum", calculate_speed(45, 125, 45, 255, 35), 35);
	check_speed("midpoint", calculate_speed(85, 125, 45, 255, 35), 145);
	check_speed("at maximum", calculate_speed(125, 125, 45, 255, 35), 255);
	check_speed("above maximum", calculate_speed(130, 125, 45, 255, 35), 255);
	check_speed("invalid range", calculate_speed(85, 45, 45, 255, 35), 0);
#endif

	return EXIT_SUCCESS;
}
