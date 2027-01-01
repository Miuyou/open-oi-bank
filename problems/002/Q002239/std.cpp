#include <bits/stdc++.h>
using namespace std;
int last[300010], cnt[300010];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int k;
        scanf("%d", &k);
        while (k--)
        {
            int x;
            scanf("%d", &x);
            if (last[x] == i)
                continue;
            last[x] = i;
            ++cnt[x];
        }
    }
    long long both = 0, either = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long c = cnt[i];
        both += c * (c - 1) / 2;
        either += c * (c - 1) / 2 + c * (m - c);
    }
    cout << both << " " << either << "\n";
}
