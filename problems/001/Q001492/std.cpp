#include <bits/stdc++.h>
using namespace std;
int cnt[65], dep[65];
void work(long long x, int &sum, int &mx)
{
    sum = mx = 0;
    for (int i = 0; x; ++i, x >>= 1)
        if (x & 1)
        {
            sum++;
            if (i == 1)
                continue;
            sum += cnt[i];
            mx = max(mx, dep[i] + 1);
        }
}
int main()
{
    for (int i = 1; i <= 60; ++i)
        work(i, cnt[i], dep[i]);
    int q;
    cin >> q;
    while (q--)
    {
        long long x;
        int sum, mx;
        cin >> x;
        work(x, sum, mx);
        cout << sum << " " << mx << "\n";
    }
}
