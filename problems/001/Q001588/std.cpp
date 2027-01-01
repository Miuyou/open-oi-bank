#include <bits/stdc++.h>
using namespace std;
int main()
{
    int k;
    string s;
    cin >> k >> s;
    int n = s.size(), w = 0, cnt = 0;
    for (int i = 0; i < n;)
    {
        int j = i + 1;
        while (j < n && s[j] == s[i])
            j++;
        if (j - i >= k)
        {
            cnt++;
            for (int t = i; t < j; ++t)
                s[w++] = s[t];
        }
        i = j;
    }
    s.resize(w);
    cout << cnt << "\n";
    if (w)
        cout << s;
    else
        cout << "EMPTY";
}
