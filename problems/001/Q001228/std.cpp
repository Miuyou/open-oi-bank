#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int first[N], cnt[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        if (!x)
            continue;
        if (!cnt[x])
            first[x] = i;
        cnt[x]++;
    }
    for (int i = 1; i <= m; ++i)
        printf("%d %d\n", first[i], cnt[i]);
}
