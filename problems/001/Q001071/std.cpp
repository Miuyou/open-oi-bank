#include <bits/stdc++.h>
using namespace std;
int main()
{
    double w, h, t;
    scanf("%lf%lf%lf", &w, &h, &t);
    printf("%.10f\n", 2 * t * w + 2 * t * (h - 2 * t));
}
