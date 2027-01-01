#include <bits/stdc++.h>
using namespace std;
long long a[200010];
int count1(long long x)
{
    return __builtin_popcountll(x);
}
int main()
{
    int n, q;
    cin >> n >> q;
    fill(a + 1, a + n + 1, 1);
    while (q--)
    {
        int t, x, y;
        cin >> t >> x >> y;
        long long k = y;
        if (t == 1)
        {
            k = a[y];
            a[y] = 0;
        }
        printf("%d\n", count1(a[x]) + count1(k) - count1(a[x] + k));
        a[x] += k;
    }
}
