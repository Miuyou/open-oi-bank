#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    double a, b;
    cin >> n >> a >> b;
    printf("%.12f\n", pow(b / a, 1.0 / (n - 1)));
}
