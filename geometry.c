#include<stdio.h>
#include<math.h>

typedef struct {
    float x;
    float y;
}Point;

float PythagoranNorm(Point p1);
Point SlowNormalize(Point p1);

int main(void) {

    Point p1;
    Point Normalized;
    float Norm;
    float Normalized_Norm;

    p1.x = 2.0f;
    p1.y = 3.0f;

    Norm = PythagoranNorm(p1);

    printf("%.2f\n", Norm);

    Normalized = SlowNormalize(p1);
    Normalized_Norm = PythagoranNorm(Normalized);
    printf("Normalized X: %.2f\nNormalized Y: %.2f\nNormalized Norm: %.2f", Normalized.x, Normalized.y, Normalized_Norm);

    return 0;
}

float PythagoranNorm(Point p1) {
    return (sqrtf(p1.x * p1.x + p1.y * p1.y));
}

// Optionally Norm could be a parameter here.
Point SlowNormalize(Point p1) {
    float Norm = PythagoranNorm(p1);
    Point p2;
    p2.x = p1.x/Norm;
    p2.y = p1.y/Norm;

    return p2;
}
