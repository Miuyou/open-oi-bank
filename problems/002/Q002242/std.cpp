#include <bits/stdc++.h>
using namespace std;
int cnt[8], a[4];
bool check()
{
    for (int skip = 0; skip < 4; ++skip)
    {
        int b[3], n = 0;
        for (int i = 0; i < 4; ++i)
            if (i != skip)
                b[n++] = a[i];
        bool ok = false;
        do
        {
            if ((b[0] & 4) && (b[1] & 2) && (b[2] & 1))
                ok = true;
        } while (next_permutation(b, b + 3));
        if (!ok)
            return false;
    }
    return true;
}
long long choose(int n, int k)
{
    if (n < k)
        return 0;
    long long ans = 1;
    for (int i = 1; i <= k; ++i)
        ans = ans * (n - i + 1) / i;
    return ans;
}
long long dfs(int p, int low)
{
    if (p == 4)
    {
        if (!check())
            return 0;
        long long ways = 1;
        for (int i = 0, j; i < 4; i = j)
        {
            j = i + 1;
            while (j < 4 && a[j] == a[i])
                ++j;
            ways *= choose(cnt[a[i]], j - i);
        }
        return ways;
    }
    long long ans = 0;
    for (int i = low; i < 8; ++i)
    {
        a[p] = i;
        ans += dfs(p + 1, i);
    }
    return ans;
}
int main()
{
    int n;
    cin >> n;
    while (n--)
    {
        string s;
        cin >> s;
        int x = 0;
        for (char c : s)
            x = x * 2 + c - '0';
        ++cnt[x];
    }
    cout << dfs(0, 0) << "\n";
}
