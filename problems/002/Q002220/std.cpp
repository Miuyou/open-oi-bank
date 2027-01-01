#include <bits/stdc++.h>
using namespace std;
bool smaller(const string &a, const string &b)
{
    if (a.size() != b.size())
        return a.size() < b.size();
    return a < b;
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
    string a, b, q, r = "0";
    cin >> a >> b;
    for (char c : a)
    {
        if (r == "0")
            r = "";
        r += c;
        int d = 0;
        while (!smaller(r, b))
        {
            r = sub(r, b);
            d++;
        }
        if (d || !q.empty())
            q += '0' + d;
    }
    if (q.empty())
        q = "0";
    cout << q << " " << r;
}
