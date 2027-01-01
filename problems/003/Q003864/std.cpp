#include <bits/stdc++.h>
using namespace std;
const int N = 300005;
long long x[N], b[N];
int q[N];
long long val(int i, long long t)
{
    return b[i] - 2 * x[i] * t;
}
bool bad(int i, int j, int k)
{
    return (__int128)(b[j] - b[i]) * (x[k] - x[j]) >= (__int128)(b[k] - b[j]) * (x[j] - x[i]);
}
int main()
{
    int n;
    cin >> n;
    int l = 0, r = 1;
    long long f = 0;
    for (int i = 1; i <= n; ++i)
    {
        int c;
        cin >> x[i] >> c;
        while (l + 1 < r && val(q[l + 1], x[i]) <= val(q[l], x[i]))
            ++l;
        f = val(q[l], x[i]) + x[i] * x[i] + c;
        b[i] = f + x[i] * x[i];
        while (l + 1 < r && bad(q[r - 2], q[r - 1], i))
            --r;
        q[r++] = i;
    }
    cout << f;
}
