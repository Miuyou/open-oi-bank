#include <bits/stdc++.h>
using namespace std;
long long len[200005], w[200005];

bool valid(int i, long long x)
{
    return x >= 0 && x <= len[i] * w[i] && x % w[i] == 0;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> len[i] >> w[i];
    while (q--)
    {
        int i, j;
        long long x, y;
        cin >> i >> x >> j >> y;
        if (i == j && valid(i, x) && valid(j, y))
            cout << (y - x) / w[i] << '\n';
        else
            cout << "NA\n";
    }
}
