#define _CRT_SECURE_NO_WARNINGS
#include <string>
#include <iostream>
using namespace std;
typedef  struct
{
    long long id; //账号
    int deposit;//余额
    char code[100];//密码
    char name[100];//姓名
}account;
account scc1[100];//创建中国南方银行第一分行账户结构体集合
int acclcount = 0;
int i;
void clear()
{
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
//清理缓冲区函数
void readFILE()
{
    FILE* fp = fopen("bankdata.txt", "r");
    if (fp == NULL) 
    {
        printf("系统打开失败！\n");
        return;
    }
    while (fscanf_s(fp, "%lld %d %s %s",
            &scc1[acclcount].id,
            &scc1[acclcount].deposit,
            scc1[acclcount].code, (unsigned)_countof(scc1[acclcount].code),
            scc1[acclcount].name, (unsigned)_countof(scc1[acclcount].name)) == 4)
        {
           
            acclcount++;
        }
        fclose(fp);
}
void saveFILE()
{
	FILE* fp = fopen("bankdata.txt", "w");
    for (int j = 0; j < acclcount; j++)
    {
        fprintf_s(fp, "%lld %d %s %s\n", scc1[j].id, scc1[j].deposit, scc1[j].code, scc1[j].name);

    }
    fclose(fp);
    cout << "数据保存成功，共保存" << acclcount << "位用户数据" << endl;
}
void Deleteaccount()
{
    for (int j = i; j < acclcount-1; j++)
    {
		scc1[j ] = scc1[j+1];
    }
    acclcount--;
	cout << "账户删除成功" << endl;
}
void Queryaccountinformation()
{
    cout << "账户ID:" << scc1[i].id << endl;
    cout << "账户姓名:" << scc1[i].name << endl;
	cout << "账户余额:" << scc1[i].deposit << endl;
}
void withdrawal()
{
    cout << "用户目前余额为:" << scc1[i].deposit << endl;
    int money;
    cout << " 请输入取出金额" << endl;
    cin >> money;
    scc1[i].deposit -= money;
    cout << "取款成功，当前余额为:" << scc1[i].deposit << endl;
}
void deposit()
{ 
    cout << "用户目前余额为:" << scc1[i].deposit << endl;
	int money;
    cout << " 请输入存入金额" << endl;
	cin >> money;
    scc1[i].deposit += money;
	cout << "存款成功，当前余额为:" << scc1[i].deposit << endl;
}
int UserServiceInterface()
{
    while (1)
    {
        cout << "================================================= " << endl;
        cout << "1.存款 " << endl;
        cout << "2.取款 " << endl;
        cout << "3.查询账户信息 " << endl;
        cout << "4.删除账户 " << endl;
        cout << "0.退出系统： " << endl;
        cout << "================================================= " << endl;
        cout << "请输入你的需要的服务： " << endl;
        int i;
        cin >> i;
        switch (i)
        {
        case 1:
            deposit();
            break;
        case 2:
            withdrawal();
            break;
        case 3:
            Queryaccountinformation();
            break;
        case 4:
            Deleteaccount();
            break;
        case 0:
            cout << "谢谢使用，再见" << endl;
            return 0;
        }
    }
    return 1;
}
void Registeraccount()
{
    long long id;
    char code[100];
    char name[100]; 
    clear();
    cout << "请输入用户姓名:" << endl;
    fgets(name,100,stdin);
    cout<<"请输入账户ID:"<<endl;
    cin >> id;
    for (int j = 0; j < acclcount; j++)
    {
        if (id==scc1[j].id)
        {
            cout << "该ID已被注册" << endl;
            return;
        }
    }
    //防止ID重复
    cout << "请输入账户密码:" << endl;
    clear();
    fgets(code, 100, stdin);
    code[strcspn(code, "\r\n")] = '\0'; 
    scc1[acclcount].id= id;
    strcpy_s(scc1[acclcount].code, sizeof(scc1[acclcount].code), code);
    strcpy_s(scc1[acclcount].name, sizeof(scc1[acclcount].name), name);
    cout << "恭喜你，用户注册成功" << endl;
    acclcount++;
}
//注册新账户
void loginaccount()
{
    long long id;
    char code[100];
	cout << "请输入账户ID:" << endl;
    cin >> id;
    for (i = 0; i <= acclcount; i++)
    {
        if (id == scc1[i].id)
        {
            break;
        }
        if (i == acclcount)
        {
            cout << "该ID不存在，请注册新用户" << endl;
            return;
        }
    }
    cout << "请输入用户密码：" << endl;
    clear();
    fgets(code, 100, stdin);
    code[strcspn(code, "\r\n")] = '\0'; 
    if (strcmp(code, scc1[i].code) == 0)
    {
        cout << "================================================= " << endl;
        printf("\n  登录成功，欢迎%s使用中国南方银行管理系统\n", scc1[i].name);
        cout << "================================================= " << endl;
        UserServiceInterface();
    }
    else
    {
        cout << "密码错误，登录失败" << endl;
        return;
    }
}
int menu()
{
    cout << "================================================= " << endl;
    cout << "              欢迎使用中国南方银行              " << endl;
    cout << "================================================= " << endl;
    cout << "1.注册新账户 " << endl;
    cout << "2.登录账户 " << endl;
    cout << "0.退出系统并保存 " << endl;
    cout << "请输入你的选择： " << endl;
    int i;
    cin >> i;
    switch (i)
    {
    case 1:
        Registeraccount();
        break;
    case 2:
        loginaccount();
        break;
    case 0:
        cout << "谢谢使用，再见" << endl;
        return 0;
    }
    return 1;
}
//开始菜单函数
int main()
{
    readFILE();

    while (menu() == 1)
    {
        // 什么都不用写
    }

    saveFILE(); 
}

