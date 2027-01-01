#include <bits/stdc++.h>
using namespace std;
long long c[4];
int main()
{
    int n;
    cin >> n;
    while (n--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        ++c[abs(x) % 2 * 2 + abs(y) % 2];
    }
    long long ans = 0;
    for (int i = 0; i < 4; ++i)
    {
        long long cur = 1;
        for (int j = 0; j < 4; ++j)
            if (j != i)
                cur *= c[j];
        ans += cur;
    }
    cout << ans;
}
