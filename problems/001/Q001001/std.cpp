#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long h, w, b;
    cin >> h >> w >> b;
    long long k = (w * b + 7) / 8;
    cout << k * h << ' ' << (k * 8 - w * b) * h;
}
