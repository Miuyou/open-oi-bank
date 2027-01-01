#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
const long long inf = 1000000000000LL;
long long l[N], r[N], leftMax[N], rightMin[N];

int main()
{
    int n;
    long long d;
    cin >> n >> d;
    rightMin[0] = inf;
    for (int i = 1; i <= n; ++i)
    {
        cin >> l[i] >> r[i];
        leftMax[i] = max(leftMax[i - 1], l[i]);
        rightMin[i] = min(rightMin[i - 1], r[i]);
    }
    long long a = 0, b = inf, best = -1;
    int cnt = 0;
    for (int i = n; i >= 1; --i)
    {
        long long x = max(leftMax[i - 1], a), y = min(rightMin[i - 1], b);
        long long val = max(0LL, y - x - d + 1);
        if (val > best)
        {
            best = val;
            cnt = 1;
        }
        else if (val == best)
            ++cnt;
        a = max(a, l[i]);
        b = min(b, r[i]);
    }
    cout << best << ' ' << cnt;
}
