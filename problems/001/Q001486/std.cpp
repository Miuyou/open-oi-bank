#include <bits/stdc++.h>
using namespace std;
string a, b, ans;
int x, y;
long long work(char u, char v, int h)
{
    long long area = 1LL << (2 * h);
    if (u != 'X' && v != 'X')
    {
        ans += u == v ? '0' : '1';
        return u == v ? 0 : area;
    }
    int old = ans.size();
    ans += 'X';
    long long cnt = 0;
    for (int i = 0; i < 4; ++i)
    {
        char p = u == 'X' ? a[x++] : u;
        char q = v == 'X' ? b[y++] : v;
        cnt += work(p, q, h - 1);
    }
    if (!cnt || cnt == area)
    {
        ans.resize(old);
        ans += cnt ? '1' : '0';
    }
    return cnt;
}
int main()
{
    int h;
    cin >> h >> a >> b;
    x = y = 1;
    long long cnt = work(a[0], b[0], h);
    cout << cnt << "\n"
         << ans;
}
