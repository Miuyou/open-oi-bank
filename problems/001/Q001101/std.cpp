#include <bits/stdc++.h>
using namespace std;
int main()
{
    int a, p, n;
    cin >> a >> p >> n;
    double ans = a * pow(p / 100.0, n);
    printf("%.12f\n", ans);
}
