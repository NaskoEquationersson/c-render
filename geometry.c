#include<stdio.h>
#include<math.h>

typedef struct {
    float x;
    float y;
}Point;

float PythagoranNorm(Point p1);

int main(void) {

    Point p1;
    float Norm;

    p1.x = 2.0f;
    p1.y = 3.0f;

    Norm = PythagoranNorm(p1);

    printf("%.2f", Norm);

    return 0;
}

float PythagoranNorm(Point p1) {
    return (sqrtf(p1.x * p1.x + p1.y * p1.y));
}
