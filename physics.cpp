#include "physics.h"

//=================================================
// Начальная расстановка. x и y — левый верхний угол.

Scene::Scene(){
  walls.push_back({300, 28, 0, 10});
  for(int i = 0; i < 5; i++){
    walls.push_back({300, 50.0 + 14*i, 0, 10});
  }
  walls.push_back({300, 156, 0, 10});

  fast.push_back({80, 30, SPEED, 4});

  for(int i = 0; i < 10; i++){
    slow.push_back({40.0 + 15*i, 49.0 + 7*i, 80.0 + 20*i, 5});
  }

  for(int i = 0; i < 5; i++){
    stack.push_back({302, 145.0 - 5*i, 0, 5});
  }
}

//=================================================
// Для каждой дорожки ищем ближайшую преграду по ходу движения.
void Scene::move_body(Body& body, double time, bool use_ccd){
  while(time > 0 && body.speed != 0){
    bool right = body.speed > 0;
    double next_x = body.x + body.speed * time;
    double stop = right ? FIELD_WIDTH - body.size : 0;
    bool wall_hit = false;

    for(const auto& wall : walls){
      if(body.y >= wall.y + wall.size || body.y + body.size <= wall.y) continue;

      // В режиме 1 быстрый квадрат может перепрыгнуть стенку за один шаг.
      if(!use_ccd && (next_x > wall.x + wall.size || next_x + body.size < wall.x)) continue;

      double edge = right ? wall.x - body.size : wall.x + wall.size;
      if(right && (edge < body.x || edge >= stop)) continue;
      if(!right && (edge > body.x || edge <= stop)) continue;
      stop = edge;
      wall_hit = true;
    }

    if((right && next_x < stop) || (!right && next_x > stop)){
      body.x = next_x;
      return;
    }

    // Доезжаем до стенки или края окна и тратим остаток времени на обратный путь.
    time -= (stop - body.x) / body.speed;
    body.x = stop;
    body.speed = -body.speed * BOUNCE;
    if(wall_hit) hits++;
  }
}

//=================================================
// Стопка падает вниз. Сначала считаем нижний блок, потом остальные.

void Scene::move_stack(double time){
  double floor_y = walls.back().y;
  for(auto& block : stack){
    block.speed += GRAVITY * time;
    block.y += block.speed * time;

    if(block.y >= floor_y - block.size){
      block.y = floor_y - block.size;
      block.speed = 0;
    }
    floor_y = block.y;
  }
}

//=================================================
// Один кадр всегда занимает 1/60 секунды.

void Scene::next_frame(int mode){
  int slow_rate = RATE;
  if(mode == ALL_FAST){
    slow_rate = FAST_RATE;
  }

  int fast_rate = slow_rate;
  if(mode == MULTI_RATE){
    fast_rate = FAST_RATE;
  }

  for(int i = 0; i < slow_rate / FRAME_RATE; i++){
    for(auto& body : slow){
      move_body(body, 1.0 / slow_rate, mode == CCD);
    }
    move_stack(1.0 / slow_rate);
  }

  // Группы не сталкиваются друг с другом, поэтому их можно считать отдельно.
  for(int i = 0; i < fast_rate / FRAME_RATE; i++){
    for(auto& body : fast){
      move_body(body, 1.0 / fast_rate, mode == CCD);
    }
  }
}

