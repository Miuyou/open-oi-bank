#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
struct info
{
    int v, cost;
    long long ways, all;
};
string s;
int pos;
info read()
{
    char c = s[pos++];
    if (c == '0' || c == '1')
        return {c - '0', 1, 1, 1};
    info a = read();
    if (c == 'N')
    {
        a.v ^= 1;
        return a;
    }
    info b = read();
    info ans = {c == 'A' ? (a.v & b.v) : (a.v | b.v), INT_MAX, 0, 2 * a.all * b.all % mod};
    for (int i = 0; i < 2; ++i)
    {
        bool stop = (c == 'A' && !a.v) || (c == 'O' && a.v);
        int k = a.cost + (stop ? 0 : b.cost);
        long long ways = a.ways * (stop ? b.all : b.ways) % mod;
        if (k < ans.cost)
        {
            ans.cost = k;
            ans.ways = ways;
        }
        else if (k == ans.cost)
            ans.ways = (ans.ways + ways) % mod;
        swap(a, b);
    }
    return ans;
}
int main()
{
    cin >> s;
    info ans = read();
    cout << ans.cost << " " << ans.ways;
}
