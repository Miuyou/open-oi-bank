#include <bits/stdc++.h>
using namespace std;
const int N = 10000 + 10;
int n, k, a[N], b[N], ans;
bool check(int d)
{
    int low = 0, high = 0;
    for (int i = 1; i <= n; ++i)
    {
        bool l = a[i] % d == 0, r = b[i] % d == 0;
        if (!l && !r)
            return false;
        if (!r)
            ++low;
        if (l)
            ++high;
    }
    return low <= k && k <= high;
}
void work(int v)
{
    for (int i = 1; i <= v / i; ++i)
    {
        if (v % i)
            continue;
        if (i > ans && check(i))
            ans = i;
        if (v / i > ans && check(v / i))
            ans = v / i;
    }
}
int main()
{
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i];
    work(a[1]);
    work(b[1]);
    cout << ans;
}
