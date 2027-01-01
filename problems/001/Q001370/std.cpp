#include <bits/stdc++.h>
using namespace std;
int last[200005], cnt[200005];

int main()
{
    int n, q;
    cin >> n >> q;
    int rounds = 0, peak = 0;
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        int t = max(last[x], last[y]) + 1;
        last[x] = last[y] = t;
        rounds = max(rounds, t);
        peak = max(peak, ++cnt[t]);
    }
    cout << rounds << ' ' << peak;
}
