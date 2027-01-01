#include <bits/stdc++.h>
using namespace std;
int D, p[6];
bool dfs(long long a, long long b, int l, int k)
{
    if (!a || !k)
        return !a && !k;
    long long lo = max(1LL * l, (b + a - 1) / a);
    long long hi = min(1LL * D - k + 1, k * b / a);
    if (lo > hi)
        return false;
    for (int x = lo; x <= hi; ++x)
    {
        p[k] = x;
        if (dfs(a * x - b, b * x, x + 1, k - 1))
            return true;
    }
    return false;
}
int main()
{
    int a, b;
    cin >> a >> b >> D;
    for (int i = 1; i <= 4; ++i)
        if (dfs(a, b, 2, i))
        {
            cout << i << "\n";
            for (int j = i; j >= 1; --j)
                cout << p[j] << (j == 1 ? '\n' : ' ');
            return 0;
        }
    cout << -1;
}
