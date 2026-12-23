#include <stdio.h>
#include <stdlib.h>

/* Calculates the distance to next waypoint from current waypoint. Waypoints are 
 * repeating patterns of roygbv.
 */
unsigned advanceRobot(char c) {
  // 0 = r, 1 = o, 2 = y, 3 = g, 4 = b, 5 = v
  static short currentPos = 0; // starting at red
  short distance = 0;

  switch (c) {
    case 'r': 
      distance = 6 - currentPos;
      currentPos = 0;
      break;
    case 'o': 
      distance = (7 - currentPos) % 6;
      currentPos = 1;
      break;
    case 'y': 
      distance = (8 - currentPos) % 6;
      currentPos = 2;
      break;
    case 'g': 
      distance = (9 - currentPos) % 6;
      currentPos = 3;
      break;
    case 'b': 
      distance = (10 - currentPos) % 6;
      currentPos = 4;
      break;
    case 'v': 
      distance = (11 - currentPos) % 6;
      currentPos = 5;
      break;
  }

  if (distance == 0) {
    return 6; // same color waypoint
  }

  return abs(distance);
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <inputfile>\n", argv[0]);
    return 1;
  }

  FILE *fp = fopen(argv[1], "r");

  if (fp == NULL) {
    fprintf(stderr, "Error reading file %s.\n", argv[1]);
    return 1;
  }

  // Read file into input variable
  char *input;
  if (fseek(fp, 0, SEEK_END) != 0) {
    fclose(fp);
    fprintf(stderr, "Error reading file %s.\n", argv[1]);
    return 1;
  }
  long size = ftell(fp);

  if (size < 0) {
    fprintf(stderr, "Error reading file %s.\n", argv[1]);
    return 1;
  }

  rewind (fp);
  input = malloc((size_t) size + 1);

  if (!input) {
    fprintf(stderr, "Error allocating memory.\n");
  }

  size_t read_bytes = fread(input, sizeof(char), (size_t) size, fp);

  if (ferror(fp)) {
    free(input);
    fclose(fp);
    fprintf(stderr, "Error reading file.\n");
    return 1;
  }

  input[read_bytes] = '\0'; // adding Null-Terminator


  unsigned totalDistance = 0;
  unsigned countR = 0;
  unsigned countO = 0;
  unsigned countY = 0;
  unsigned countG = 0;
  unsigned countB = 0;
  unsigned countV = 0;

  unsigned waypointCounter;
  
  for (waypointCounter = 0; waypointCounter < read_bytes; waypointCounter++) {
    char c = input[waypointCounter];

    // First part of puzzle
    totalDistance += advanceRobot((char) c);

    // Second part of puzzle
    switch (c) {
      case 'r':
        countR++;
        break;
      case 'o':
        countO++;
        break;
      case 'y':
        countY++;
        break;
      case 'g':
        countG++;
        break;
      case 'b':
        countB++;
        break;
      case 'v':
        countV++;
        break;
    }
  }

  printf("Total distance with old program: %d\n", totalDistance);
  printf("Total waypoints: %d\n", waypointCounter);

  printf("R: %d, V: %d, B: %d, G: %d, Y: %d, O: %d\n", countR, countV, countB, countG, countY, countO);

  advanceRobot('r'); // reset robot

  unsigned newDistance = countR * 6;
  if (countV) {
    newDistance += advanceRobot('v') + (countV - 1) * 6;
  }
  if (countB) {
    newDistance += advanceRobot('b') + (countB - 1) * 6;
  } 
  if (countG) {
    newDistance += advanceRobot('g') + (countG - 1) * 6;
  } 
  if (countY) {
    newDistance += advanceRobot('y') + (countY - 1) * 6;
  } 
  if (countO) {
    newDistance += advanceRobot('o') + (countO - 1) * 6;
  } 

  printf("New Distance: %d\n", newDistance);

  if (ferror(fp)) {
    fprintf(stderr, "I/O error reading file %s.\n", argv[1]);
  }

  fclose(fp);
}