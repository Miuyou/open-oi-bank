#include <bits/stdc++.h>
using namespace std;
long long a[200010];
int main()
{
    int n;
    cin >> n;
    long long s = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        s ^= a[i];
    }
    int cnt = 0, id = 0;
    long long best = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long y = a[i] ^ s;
        if (y >= a[i])
            continue;
        ++cnt;
        if (!id || best > a[i] - y)
        {
            best = a[i] - y;
            id = i;
        }
    }
    cout << cnt << " " << id << " " << best;
}
