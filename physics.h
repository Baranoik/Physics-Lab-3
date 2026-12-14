#ifndef PHYSICS_H_
#define PHYSICS_H_

#include "constans.h"
#include <vector>

struct Body {
  double x, y, speed, size;
};

class Scene {
public:
  std::vector<Body> walls, slow, fast, stack;
  int hits = 0;

  Scene();
  void move_body(Body& body, double time, bool use_ccd);
  void move_stack(double time);
  void next_frame(int mode);
};

#endif
