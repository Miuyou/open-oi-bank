#include <bits/stdc++.h>
using namespace std;
int main()
{
    int a, b;
    cin >> a >> b;
    double x = (double)a / b;
    cout << (int)floor(x) << ' ' << (int)ceil(x) << ' ' << (int)round(x);
}
