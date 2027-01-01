#include <bits/stdc++.h>
using namespace std;
int main()
{
    double a, b, t, k;
    cin >> a >> b >> t >> k;
    printf("%.12f\n", b + (a - b) * exp(-t / k));
}
