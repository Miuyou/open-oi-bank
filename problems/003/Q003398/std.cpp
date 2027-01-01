#include <bits/stdc++.h>
using namespace std;
struct Node
{
    long long cnt, sum;
} f[65][2];
int a[65], b, d;
Node dfs(int i, bool lim, bool start)
{
    if (!i)
        return {1, !start && d == 0};
    if (!lim && f[i][start].cnt)
        return f[i][start];
    Node ans = {0, 0};
    int hi = lim ? a[i] : b - 1;
    for (int j = 0; j <= hi; ++j)
    {
        bool ok = start || j != 0;
        Node t = dfs(i - 1, lim && j == hi, ok);
        ans.cnt += t.cnt;
        ans.sum += t.sum;
        if (ok && j == d)
            ans.sum += t.cnt;
    }
    if (!lim)
        f[i][start] = ans;
    return ans;
}
int main()
{
    long long n;
    cin >> n >> b >> d;
    int m = 0;
    do
    {
        a[++m] = n % b;
        n /= b;
    } while (n);
    cout << dfs(m, 1, 0).sum;
}
