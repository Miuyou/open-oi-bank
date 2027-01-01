#include <bits/stdc++.h>
using namespace std;
int l[200010], r[200010];
long long L[65], R[65];
void dfs(int x, int h, long long p)
{
    if (!x)
        return;
    if (!L[h])
        L[h] = p;
    R[h] = p;
    dfs(l[x], h + 1, p * 2);
    dfs(r[x], h + 1, p * 2 + 1);
}

int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> r[i];
    dfs(1, 1, 1);
    long long ans = 0;
    int id = 0;
    for (int i = 1; i <= 60 && L[i]; ++i)
        if (R[i] - L[i] + 1 > ans)
        {
            ans = R[i] - L[i] + 1;
            id = i;
        }
    cout << ans << ' ' << id;
}
