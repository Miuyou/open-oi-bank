#include <bits/stdc++.h>
using namespace std;
long long a[200005];

int main()
{
    int n, q, bad = 0;
    long long m, used = 0, peak = 0;
    cin >> n >> m >> q;
    while (q--)
    {
        int i;
        long long s;
        cin >> i >> s;
        if (s > m - used)
        {
            ++bad;
            continue;
        }
        used += s;
        peak = max(peak, used);
        used -= a[i];
        a[i] = s;
    }
    cout << bad << ' ' << peak << ' ' << used;
}
