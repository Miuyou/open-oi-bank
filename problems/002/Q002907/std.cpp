#include <bits/stdc++.h>
using namespace std;
int pos(const string &s)
{
    int n = s.size(), i = 0, j = 1, k = 0;
    while (i < n && j < n && k < n)
    {
        char x = s[(i + k) % n], y = s[(j + k) % n];
        if (x == y)
        {
            k++;
            continue;
        }
        if (x > y)
        {
            i += k + 1;
            if (i == j)
                i++;
        }
        else
        {
            j += k + 1;
            if (i == j)
                j++;
        }
        k = 0;
    }
    return min(i, j);
}
string get(const string &s)
{
    int p = pos(s);
    return s.substr(p) + s.substr(0, p);
}
map<string, int> cnt;
int main()
{
    int n;
    cin >> n;
    long long ans = 0;
    while (n--)
    {
        string s;
        cin >> s;
        string t = get(s);
        reverse(s.begin(), s.end());
        int &x = cnt[min(t, get(s))];
        ans += x;
        x++;
    }
    cout << ans;
}
