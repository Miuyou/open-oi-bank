#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
int son[N][26], pass[N], finish[N], tot;
void change(const string &s, int d)
{
    int x = 0;
    pass[x] += d;
    for (char c : s)
    {
        int &v = son[x][c - 'a'];
        if (!v)
            v = ++tot;
        x = v;
        pass[x] += d;
    }
    finish[x] += d;
}
long long cnt, total;
void contribute(const string &s, int sign)
{
    int x = 0, d = 0;
    for (char c : s)
    {
        int y = son[x][c - 'a'];
        long long v = pass[x] - finish[x] - (y ? pass[y] : 0);
        cnt += sign * v;
        total += sign * v * d;
        if (!y)
            return;
        ++d;
        x = y;
    }
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        char op;
        string s;
        cin >> op >> s;
        if (op == '+')
        {
            contribute(s, 1);
            change(s, 1);
        }
        else
        {
            change(s, -1);
            contribute(s, -1);
        }
        cout << cnt << " " << total << "\n";
    }
}
