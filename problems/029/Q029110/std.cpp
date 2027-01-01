#include <bits/stdc++.h>
using namespace std;

const int N = 200010;
int color[N];
long long c[N], cnt[3], first_col[3];
bool pre[N], suf[N];

void count_range(long long l, long long r, int banned)
{
    for (int x = 1; x <= 2; ++x)
    {
        long long p = l;
        if ((x + p) % 2 == banned)
            ++p;
        if (p > r)
            continue;
        if (cnt[x] == 0)
            first_col[x] = p;
        cnt[x] += (r - p) / 2 + 1;
    }
}

int main()
{
    long long n;
    int k;
    cin >> n >> k;
    for (int i = 1; i <= k; ++i)
    {
        int x;
        cin >> x >> c[i];
        color[i] = int((x + c[i]) % 2);
    }
    c[k + 1] = n + 1;
    pre[0] = suf[k + 1] = true;
    for (int i = 2; i < k; i += 2)
        pre[i] = pre[i - 2] && color[i - 1] != color[i];
    for (int i = k - 1; i >= 2; i -= 2)
        suf[i] = suf[i + 2] && color[i] != color[i + 1];
    for (int i = 1; i <= k; i += 2)
    {
        if (!pre[i - 1] || !suf[i + 1])
            continue;
        count_range(c[i - 1] + 1, c[i] - 1, color[i]);
        count_range(c[i] + 1, c[i + 1] - 1, color[i]);
    }
    for (int x = 1; x <= 2; ++x)
        cout << cnt[x] << ' ' << first_col[x] << '\n';
    return 0;
}
