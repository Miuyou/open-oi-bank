#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, m;
    int q, bad = 0, miss = 0;
    cin >> n >> m >> q;
    while (q--)
    {
        long long i, j;
        cin >> i >> j;
        if (0 <= i && i < n && 0 <= j && j < m)
            continue;
        ++bad;
        long long p = i * m + j;
        if (0 <= p && p < n * m)
            ++miss;
    }
    cout << bad << ' ' << miss;
}
