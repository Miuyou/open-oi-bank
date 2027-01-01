#include <bits/stdc++.h>
using namespace std;
int main()
{
    double x;
    cin >> x;
    int a = (int)x;
    double b = x - a;
    if (b == 0)
        b = 0;
    printf("%d %.1f\n", a, b);
}
