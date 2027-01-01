#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, w;
    cin >> n >> w;
    long long m = (n + w - 1) / w, p = 1;
    int k = 0;
    while (p < m)
    {
        p *= 2;
        ++k;
    }
    cout << k << ' ' << p - m;
}
