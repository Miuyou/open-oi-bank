#include <bits/stdc++.h>
using namespace std;
int l[300010], r[300010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        l[i] = i == 1 ? n : i - 1;
        r[i] = i == n ? 1 : i + 1;
    }
    for (int i = 1, x, k; i <= n; ++i)
    {
        cin >> x >> k;
        for (int j = 0; j < k; ++j)
            x = r[x];
        for (int j = 0; j > k; --j)
            x = l[x];
        l[r[x]] = l[x];
        r[l[x]] = r[x];
        printf("%d%c", x, i == n ? '\n' : ' ');
    }
}
