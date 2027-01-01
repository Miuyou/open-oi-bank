#include <bits/stdc++.h>
using namespace std;
struct number
{
    bool neg;
    string s;
};
number read()
{
    string a;
    cin >> a;
    int i = a[0] == '-' || a[0] == '+';
    while (i + 1 < (int)a.size() && a[i] == '0')
        i++;
    return {a[0] == '-' && a[i] != '0', a.substr(i)};
}
bool smaller(const number &a, const number &b)
{
    if (a.neg != b.neg)
        return a.neg;
    if (a.s.size() != b.s.size())
        return a.neg ? a.s.size() > b.s.size() : a.s.size() < b.s.size();
    return a.neg ? a.s > b.s : a.s < b.s;
}
int main()
{
    int n, pos = 1, cnt = 1;
    cin >> n;
    number ans = read();
    for (int i = 2; i <= n; ++i)
    {
        number a = read();
        if (smaller(a, ans))
        {
            ans = a;
            pos = i;
            cnt = 1;
        }
        else if (a.neg == ans.neg && a.s == ans.s)
            cnt++;
    }
    if (ans.neg)
        cout << "-";
    cout << ans.s << "\n"
         << pos << " " << cnt;
}
