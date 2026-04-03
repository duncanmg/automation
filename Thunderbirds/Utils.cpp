// between 1 and 90.

int cw(int s) {
	return 90 + s;
}
// Three helper functions for the continuous servos. cw and ccw take a positive integer

int ccw(int s) {
	return 90 - s;
}

int stop() {
	return 90;
}
