#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int n, lg, rk[19][N], a[N], b[N], cnt[N], st[N];
int num[N];
long long sum[N];
char s[N];
vector<array<int, 3>> runs;

void radix(int x[], int y[], int key[], int len, int m)
{
    fill(cnt, cnt + m + 1, 0);
    for (int i = 1; i <= len; ++i)
        cnt[key[x[i]]]++;
    for (int i = 1; i <= m; ++i)
        cnt[i] += cnt[i - 1];
    for (int i = len; i >= 1; --i)
        y[cnt[key[x[i]]]--] = x[i];
}

void build()
{
    for (int i = 1; i <= n; ++i)
        rk[0][i] = s[i] - 'a' + 1;
    int m = 26;
    for (int d = 1; 2 * d <= n; d *= 2)
    {
        int len = n - 2 * d + 1;
        int *p = rk[lg], *q = rk[lg + 1];
        for (int i = 1; i <= len; ++i)
            a[i] = i;
        radix(a, b, p + d, len, m);
        radix(b, a, p, len, m);
        m = 0;
        for (int i = 1; i <= len; ++i)
        {
            int x = a[i], y = a[i - 1];
            if (i == 1 || p[x] != p[y] || p[x + d] != p[y + d])
                ++m;
            q[x] = m;
        }
        ++lg;
    }
}

int rightlen(int x, int y)
{
    int len = 0;
    for (int h = lg; h >= 0; --h)
    {
        int d = 1 << h;
        if (y + d <= n + 1 && rk[h][x] == rk[h][y])
        {
            x += d;
            y += d;
            len += d;
        }
    }
    return len;
}

int leftlen(int x, int y)
{
    int len = 0;
    for (int h = lg; h >= 0; --h)
    {
        int d = 1 << h;
        if (x > d && rk[h][x - d] == rk[h][y - d])
        {
            x -= d;
            y -= d;
            len += d;
        }
    }
    return len;
}

void scan(bool rev)
{
    int top = 0;
    for (int i = n; i >= 1; --i)
    {
        while (top)
        {
            int j = st[top], v = rightlen(i, j);
            if (j + v > n || (rev ? s[j + v] > s[i + v] : s[j + v] < s[i + v]))
            {
                int u = leftlen(i, j), p = j - i;
                if (u + v >= p)
                    runs.push_back({i - u, j + v - 1, p});
                break;
            }
            --top;
        }
        st[++top] = i;
    }
}

int main()
{
    cin >> (s + 1);
    n = strlen(s + 1);
    build();
    scan(0);
    scan(1);
    sort(runs.begin(), runs.end());
    runs.erase(unique(runs.begin(), runs.end()), runs.end());
    cout << runs.size() << "\n";
    for (auto [l, r, p] : runs)
    {
        num[l + p - 1]++;
        num[r - p + 1]--;
        sum[l + p - 1] += p;
        sum[r - p + 1] -= p;
    }
    for (int i = 1; i < n; ++i)
    {
        num[i] += num[i - 1];
        sum[i] += sum[i - 1];
        printf("%d %lld\n", num[i], sum[i]);
    }
}
