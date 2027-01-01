#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m, l, r, x, p;
    cin >> n >> m >> l >> r >> x >> p;
    cout << p - n * (m - l - r) - x;
}
