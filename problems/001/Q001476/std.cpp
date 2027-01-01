#include <bits/stdc++.h>
using namespace std;
struct node
{
    int pre, suf;
};
string s;
int ans, sum;
node work(int l, int r)
{
    if (l == r)
    {
        int t = s[l] == '1';
        return {t, t};
    }
    int mid = (l + r) / 2;
    node a = work(l, mid), b = work(mid + 1, r);
    if (a.suf && b.pre)
    {
        int t = a.suf + b.pre;
        sum += t;
        ans = max(ans, t);
    }
    if (a.pre == mid - l + 1)
        a.pre += b.pre;
    if (b.suf == r - mid)
        b.suf += a.suf;
    return {a.pre, b.suf};
}
int main()
{
    cin >> s;
    work(0, s.size() - 1);
    cout << sum << " " << ans;
}
