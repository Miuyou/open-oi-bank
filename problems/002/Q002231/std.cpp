#include <bits/stdc++.h>
using namespace std;
string add(const string &a, const string &b)
{
    string c;
    int i = (int)a.size() - 1, j = (int)b.size() - 1, t = 0;
    while (i >= 0 || j >= 0 || t)
    {
        if (i >= 0)
            t += a[i--] - '0';
        if (j >= 0)
            t += b[j--] - '0';
        c += '0' + t % 10;
        t /= 10;
    }
    reverse(c.begin(), c.end());
    return c;
}
string sub(const string &a, const string &b)
{
    string c;
    int j = (int)b.size() - 1, t = 0;
    for (int i = (int)a.size() - 1; i >= 0; --i)
    {
        int x = a[i] - '0' - t;
        if (j >= 0)
            x -= b[j--] - '0';
        t = x < 0;
        if (t)
            x += 10;
        c += '0' + x;
    }
    while (c.size() > 1 && c.back() == '0')
        c.pop_back();
    reverse(c.begin(), c.end());
    return c;
}
int main()
{
    int n, k;
    cin >> n >> k;
    deque<string> q;
    string sum = "1", ans;
    q.push_back(sum);
    for (int i = 1; i <= n; ++i)
    {
        ans = sum;
        q.push_back(ans);
        sum = add(sum, ans);
        if ((int)q.size() > k)
        {
            sum = sub(sum, q.front());
            q.pop_front();
        }
    }
    cout << ans;
}
