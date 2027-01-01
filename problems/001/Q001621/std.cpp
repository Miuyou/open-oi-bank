#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, k;
    string s, t;
    cin >> n >> k >> s;
    int pos = 0;
    for (int i = 1; i <= k; ++i)
    {
        if (s[i] != '0' && s[i] < s[pos])
            pos = i;
    }
    k -= pos;
    for (int i = pos + 1; i < n; ++i)
    {
        while (k && !t.empty() && t.back() > s[i])
        {
            t.pop_back();
            --k;
        }
        t += s[i];
    }
    t.resize(t.size() - k);
    cout << s[pos] << t;
}
