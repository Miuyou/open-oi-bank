#include <bits/stdc++.h>
using namespace std;
int a[15], p[15];
int main()
{
    int n, ans = 0;
    long long b;
    cin >> n >> b;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        p[i] = i;
    }
    do
    {
        if (p[2] > p[n])
            continue;
        long long s = abs(a[p[n]] - a[1]);
        for (int i = 2; i <= n; ++i)
            s += abs(a[p[i]] - a[p[i - 1]]);
        if (s <= b)
            ++ans;
    } while (next_permutation(p + 2, p + n + 1));
    cout << ans;
}
