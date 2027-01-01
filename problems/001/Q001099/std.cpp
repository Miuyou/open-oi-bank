#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, b;
    int u, v;
    cin >> a >> b >> u >> v;
    double l = a / 4.0, r = b / 4.0;
    long long x = u ? ceil(l) : floor(l) + 1;
    long long y = v ? floor(r) : ceil(r) - 1;
    cout << max(0LL, y - x + 1);
}
