#include <bits/stdc++.h>
using namespace std;
int p[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53};
long long ans;
void dfs(int i, int last, int k, long long x)
{
    if (k == 1)
    {
        ans = min(ans, x);
        return;
    }
    if (i == 16)
        return;
    for (int j = 1; j <= last; ++j)
    {
        if (x > (ans - 1) / p[i])
            break;
        x *= p[i];
        if (k % (j + 1) == 0)
            dfs(i + 1, j, k / (j + 1), x);
    }
}
int main()
{
    long long l;
    int k;
    cin >> l >> k;
    ans = l + 1;
    dfs(0, 60, k, 1);
    cout << (ans > l ? -1 : ans);
}
