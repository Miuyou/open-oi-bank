#include <bits/stdc++.h>
using namespace std;
pair<string, int> divide(const string &a, int b)
{
    long long r = 0;
    string s;
    for (char c : a)
    {
        r = r * 10 + c - '0';
        int x = r / b;
        if (x || !s.empty())
            s += '0' + x;
        r %= b;
    }
    if (s.empty())
        s = "0";
    return {s, r};
}
int pos[1000010];
int main()
{
    string a, s;
    int b;
    cin >> a >> b;
    auto [q, r] = divide(a, b);
    cout << q;
    if (!r)
        return 0;
    fill(pos, pos + b, -1);
    while (r && pos[r] < 0)
    {
        pos[r] = s.size();
        r *= 10;
        s += '0' + r / b;
        r %= b;
    }
    if (r)
    {
        s.insert(pos[r], "(");
        s += ')';
    }
    cout << "." << s;
}
