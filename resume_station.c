/*
 * resume_station.c  ——  简历生成器（C 语言控制台版）
 * 由 resume-station.html 改写而来：填简历、选模板、解锁、导出 HTML
 *
 * 平台：Windows（Windows Console API 设置 UTF-8 与清屏）
 * 编译（MSVC）:
 *   cl /W4 /O2 /utf-8 /Fe:resume_station.exe resume_station.c
 * 编译（MinGW-w64）:
 *   gcc -std=c99 -Wall -Wextra -O2 -o resume_station.exe resume_station.c
 * 运行:
 *   resume_station.exe
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

/* ==================== 配置 ==================== */
#define UNLOCK_CODE "RESUME2026"        /* 高级模板解锁码 */
#define DATA_FILE   "resume_data.dat"   /* 简历存档文件 */
#define OUT_FILE    "resume.html"       /* 导出的 HTML 简历 */

/* 模板编号 */
#define TPL_BASIC    0
#define TPL_PRO      1
#define TPL_CREATIVE 2
#define TPL_MINIMAL  3

/* ==================== 数据结构 ==================== */
typedef struct {
    char name[64];
    char target[80];
    char phone[64];
    char email[128];
    char site[160];
    char school[160];
    char school_time[80];
    char degree[40];
    char job[160];
    char job_time[80];
    char job_desc[1200];
    char proj[160];
    char proj_desc[1200];
    char skills[300];
    char awards[1200];
    char summary[1200];
    int  tpl;        /* 当前模板编号 */
    int  unlocked;   /* 是否已解锁高级模板 */
} Resume;

static Resume g_r;

/* ==================== 控制台工具 ==================== */

static void init_console(void)
{
    SetConsoleOutputCP(CP_UTF8);   /* 让中文正常显示 */
}

static void clear_screen(void)
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (!GetConsoleScreenBufferInfo(h, &csbi)) return;
    COORD pos = { 0, 0 };
    DWORD cells = (DWORD)csbi.dwSize.X * (DWORD)csbi.dwSize.Y;
    DWORD written = 0;
    FillConsoleOutputCharacterA(h, ' ', cells, pos, &written);
    FillConsoleOutputAttribute(h, csbi.wAttributes, cells, pos, &written);
    SetConsoleCursorPosition(h, pos);
}

/* 读取一行输入（去掉末尾换行） */
static void read_line(const char *prompt, char *buf, size_t size)
{
    printf("%s", prompt);
    if (fgets(buf, (int)size, stdin)) {
        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n') buf[len - 1] = '\0';
        else if (len > 0 && buf[len - 1] == '\r') buf[len - 1] = '\0';
    } else {
        buf[0] = '\0';
    }
}

/* 读取多行文本，每行一条，输入 END 单独一行结束 */
static void read_multiline(const char *prompt, char *buf, size_t size)
{
    char line[600];
    printf("%s（每行一条，单独输入 END 结束）:\n", prompt);
    buf[0] = '\0';
    for (;;) {
        printf("  > ");
        if (!fgets(line, sizeof(line), stdin)) break;
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') line[len - 1] = '\0';
        if (strcmp(line, "END") == 0) break;
        if (line[0] == '\0') continue;
        if (strlen(buf) + strlen(line) + 2 < size) {
            if (buf[0] != '\0') strcat(buf, "\n");
            strcat(buf, line);
        }
    }
}

/* 暂停等待回车 */
static void pause_return(void)
{
    printf("\n按回车键继续...");
    (void)getchar();
}

/* ==================== 示例数据（C++ 方向） ==================== */

static void init_sample(void)
{
    memset(&g_r, 0, sizeof(g_r));
    strcpy(g_r.name, "张三");
    strcpy(g_r.target, "C++ 开发工程师");
    strcpy(g_r.phone, "138-0000-0000");
    strcpy(g_r.email, "zhangsan@email.com");
    strcpy(g_r.site, "github.com/zhangsan");
    strcpy(g_r.school, "XX 大学 · 计算机科学与技术");
    strcpy(g_r.school_time, "2022.09 - 2026.06");
    strcpy(g_r.degree, "本科");
    strcpy(g_r.job, "XX 科技 · C++ 开发实习生");
    strcpy(g_r.job_time, "2025.07 - 2025.12");
    strcpy(g_r.job_desc,
        "基于 C++11 开发高并发服务端模块，负责核心逻辑设计与实现\n"
        "使用智能指针与对象池管理内存，内存泄漏问题减少 90%\n"
        "通过线程池与无锁队列优化，接口平均响应时间下降 35%\n"
        "配合团队完成 3 次版本迭代，线上零事故");
    strcpy(g_r.proj, "高性能网络聊天服务器");
    strcpy(g_r.proj_desc,
        "基于 C++11 + muduo 网络库开发，独立负责服务端架构设计\n"
        "实现 Reactor 事件循环与线程池，支持 5000+ 并发连接\n"
        "使用 Protocol Buffers 设计通信协议，降低带宽占用\n"
        "获校级创新创业大赛二等奖");
    strcpy(g_r.skills, "C++, STL, C++11/14/17, Qt, Linux, CMake, MySQL, Git");
    strcpy(g_r.awards,
        "英语六级 520 分\n"
        "全国计算机等级考试二级 C++\n"
        "校级一等奖学金（2024）\n"
        "程序设计基础（C&C++）课程优秀");
    strcpy(g_r.summary,
        "扎实的 C++ 基础，熟悉 STL 与面向对象设计，了解现代 C++ 特性；"
        "重视代码质量与性能优化，有良好的工程实践习惯；沟通主动，能在团队中高效协作。");
    g_r.tpl = TPL_BASIC;
    g_r.unlocked = 0;
}

/* ==================== 编辑简历 ==================== */

static void edit_resume(void)
{
    printf("========== 编辑简历（直接回车保留原值）==========\n\n");
    read_line("姓名: ", g_r.name, sizeof(g_r.name));
    read_line("求职意向: ", g_r.target, sizeof(g_r.target));
    read_line("电话: ", g_r.phone, sizeof(g_r.phone));
    read_line("邮箱: ", g_r.email, sizeof(g_r.email));
    read_line("个人网站/GitHub: ", g_r.site, sizeof(g_r.site));
    printf("\n--- 教育经历 ---\n");
    read_line("学校与专业: ", g_r.school, sizeof(g_r.school));
    read_line("时间: ", g_r.school_time, sizeof(g_r.school_time));
    read_line("学历: ", g_r.degree, sizeof(g_r.degree));
    printf("\n--- 工作 / 实习经历 ---\n");
    read_line("公司 · 岗位: ", g_r.job, sizeof(g_r.job));
    read_line("时间: ", g_r.job_time, sizeof(g_r.job_time));
    read_multiline("工作内容", g_r.job_desc, sizeof(g_r.job_desc));
    printf("\n--- 项目经历 ---\n");
    read_line("项目名称: ", g_r.proj, sizeof(g_r.proj));
    read_multiline("项目描述", g_r.proj_desc, sizeof(g_r.proj_desc));
    printf("\n--- 技能与证书 ---\n");
    read_line("技能标签（逗号分隔）: ", g_r.skills, sizeof(g_r.skills));
    read_multiline("证书 / 获奖", g_r.awards, sizeof(g_r.awards));
    printf("\n--- 自我评价 ---\n");
    read_multiline("自我评价", g_r.summary, sizeof(g_r.summary));
    printf("\n简历已更新。\n");
    pause_return();
}

/* ==================== 查看简历 ==================== */

static void show_resume(void)
{
    static const char *names[] = { "经典基础", "专业商务", "创意突出", "极简雅致" };
    clear_screen();
    printf("========== 简历预览（模板：%s）==========\n\n", names[g_r.tpl]);
    printf("  %s  ——  %s\n", g_r.name[0] ? g_r.name : "你的姓名", g_r.target);
    printf("  %s | %s | %s\n\n", g_r.phone, g_r.email, g_r.site);

    printf("【教育经历】\n  %s  %s  %s\n\n", g_r.school, g_r.degree, g_r.school_time);
    printf("【实习经历】\n  %s  %s\n", g_r.job, g_r.job_time);
    if (g_r.job_desc[0]) {
        char buf[1200];
        strcpy(buf, g_r.job_desc);
        char *p = strtok(buf, "\n");
        while (p) { printf("    · %s\n", p); p = strtok(NULL, "\n"); }
    }
    printf("\n【项目经历】\n  %s\n", g_r.proj);
    if (g_r.proj_desc[0]) {
        char buf[1200];
        strcpy(buf, g_r.proj_desc);
        char *p = strtok(buf, "\n");
        while (p) { printf("    · %s\n", p); p = strtok(NULL, "\n"); }
    }
    printf("\n【技能】\n  %s\n\n", g_r.skills);
    printf("【证书与获奖】\n");
    if (g_r.awards[0]) {
        char buf[1200];
        strcpy(buf, g_r.awards);
        char *p = strtok(buf, "\n");
        while (p) { printf("    · %s\n", p); p = strtok(NULL, "\n"); }
    }
    printf("\n【自我评价】\n  %s\n", g_r.summary);
    pause_return();
}

/* ==================== 保存 / 加载 ==================== */

static void save_resume(void)
{
    FILE *f = fopen(DATA_FILE, "wb");
    if (!f) { printf("保存失败：无法打开文件 %s\n", DATA_FILE); pause_return(); return; }
    if (fwrite(&g_r, sizeof(g_r), 1, f) != 1) {
        printf("保存失败：写入错误\n");
    } else {
        printf("已保存到 %s\n", DATA_FILE);
    }
    fclose(f);
    pause_return();
}

static void load_resume(void)
{
    FILE *f = fopen(DATA_FILE, "rb");
    Resume tmp;
    if (!f) { printf("没有找到存档 %s\n", DATA_FILE); pause_return(); return; }
    if (fread(&tmp, sizeof(tmp), 1, f) != 1) {
        printf("加载失败：文件格式不正确\n");
    } else {
        g_r = tmp;
        printf("已从 %s 加载简历\n", DATA_FILE);
    }
    fclose(f);
    pause_return();
}

/* ==================== 模板与解锁 ==================== */

static void choose_template(void)
{
    printf("========== 选择模板 ==========\n");
    printf("  1) 经典基础  %s\n", "（免费）");
    printf("  2) 专业商务  %s\n", g_r.unlocked ? "（已解锁）" : "（需解锁 ¥9.9）");
    printf("  3) 创意突出  %s\n", g_r.unlocked ? "（已解锁）" : "（需解锁 ¥9.9）");
    printf("  4) 极简雅致  %s\n", g_r.unlocked ? "（已解锁）" : "（需解锁 ¥9.9）");
    printf("请选择 1~4（回车取消）: ");
    char line[32];
    if (!fgets(line, sizeof(line), stdin)) return;
    int choice = atoi(line);
    if (choice < 1 || choice > 4) return;
    if (choice > 1 && !g_r.unlocked) {
        printf("\n该模板需解锁（收款码由站长配置，付款后获取解锁码）。\n");
        printf("输入解锁码（回车取消）: ");
        if (!fgets(line, sizeof(line), stdin)) return;
        line[strcspn(line, "\r\n")] = '\0';
        if (strcmp(line, UNLOCK_CODE) != 0) { printf("解锁码不正确。\n"); pause_return(); return; }
        g_r.unlocked = 1;
        printf("解锁成功！高级模板已开放。\n");
    }
    g_r.tpl = choice - 1;
    printf("已切换到模板 %d\n", choice);
    pause_return();
}

/* ==================== 导出 HTML ==================== */

/* HTML 特殊字符转义 */
static void html_escape(const char *src, char *dst, size_t cap)
{
    size_t j = 0;
    for (size_t i = 0; src[i] && j + 6 < cap; ++i) {
        switch (src[i]) {
            case '&': memcpy(dst + j, "&amp;", 5); j += 5; break;
            case '<': memcpy(dst + j, "&lt;", 4); j += 4; break;
            case '>': memcpy(dst + j, "&gt;", 4); j += 4; break;
            case '"': memcpy(dst + j, "&quot;", 6); j += 6; break;
            default: dst[j++] = src[i];
        }
    }
    dst[j] = '\0';
}

/* 把换行转换为 <br> */
static void nl2br(const char *src, char *dst, size_t cap)
{
    char tmp[4096];
    html_escape(src, tmp, sizeof(tmp));
    size_t j = 0;
    for (size_t i = 0; tmp[i] && j + 5 < cap; ++i) {
        if (tmp[i] == '\n') { memcpy(dst + j, "<br>", 4); j += 4; }
        else dst[j++] = tmp[i];
    }
    dst[j] = '\0';
}

static void export_html(void)
{
    if (g_r.tpl != TPL_BASIC && !g_r.unlocked) {
        printf("当前模板尚未解锁，请先解锁。\n");
        pause_return();
        return;
    }
    FILE *f = fopen(OUT_FILE, "w");
    if (!f) { printf("导出失败：无法创建 %s\n", OUT_FILE); pause_return(); return; }

    char name[512], target[512], phone[512], email[512], site[512];
    char school[512], job[512], job_time[512], proj[512], skills[512];
    char job_desc[8192], proj_desc[8192], awards[8192], summary[4096];
    html_escape(g_r.name, name, sizeof(name));
    html_escape(g_r.target, target, sizeof(target));
    html_escape(g_r.phone, phone, sizeof(phone));
    html_escape(g_r.email, email, sizeof(email));
    html_escape(g_r.site, site, sizeof(site));
    html_escape(g_r.school, school, sizeof(school));
    html_escape(g_r.job, job, sizeof(job));
    html_escape(g_r.job_time, job_time, sizeof(job_time));
    html_escape(g_r.proj, proj, sizeof(proj));
    html_escape(g_r.skills, skills, sizeof(skills));
    nl2br(g_r.job_desc, job_desc, sizeof(job_desc));
    nl2br(g_r.proj_desc, proj_desc, sizeof(proj_desc));
    nl2br(g_r.awards, awards, sizeof(awards));
    nl2br(g_r.summary, summary, sizeof(summary));

    const char *theme = "";
    if (g_r.tpl == TPL_PRO) theme = "h3{border-color:#5b8cff;color:#5b8cff}h1{color:#1b3a75}";
    else if (g_r.tpl == TPL_CREATIVE) theme = "h3{border-color:#ff9a4d;color:#c2622a}h1{color:#c2622a}";
    else if (g_r.tpl == TPL_MINIMAL) theme = "body{font-family:Georgia,serif}h3{border-color:#999}";

    fprintf(f,
"<!DOCTYPE html><html lang=\"zh-CN\"><head><meta charset=\"UTF-8\">"
"<title>%s - 简历</title><style>"
"body{max-width:760px;margin:40px auto;padding:30px;font-family:'Segoe UI','Microsoft YaHei',sans-serif;color:#1a1a1a;line-height:1.7}"
"h1{font-size:28px;margin-bottom:4px}.contact{color:#555;font-size:13px;margin-bottom:18px}"
"h3{font-size:14px;letter-spacing:2px;border-bottom:2px solid #333;padding-bottom:5px;margin:20px 0 9px}"
".item{margin-bottom:11px}.head{font-weight:700}.right{float:right;font-weight:400;color:#666;font-size:12px}"
".desc{color:#444}.skills{display:flex;flex-wrap:wrap;gap:6px}.skill{background:#eef1f7;border-radius:4px;padding:3px 9px;font-size:12px}"
"%s"
"@media print{body{margin:0;padding:10px}}"
"</style></head><body>"
"<h1>%s</h1><div class=\"contact\">%s · %s · %s · %s</div>"
"<div><h3>教育经历 EDUCATION</h3><div class=\"item\"><span class=\"head\">%s</span>"
"<span class=\"right\">%s · %s</span></div></div>"
"<div><h3>实习经历 EXPERIENCE</h3><div class=\"item\"><span class=\"head\">%s</span>"
"<span class=\"right\">%s</span></div><div class=\"desc\">%s</div></div>"
"<div><h3>项目经历 PROJECTS</h3><div class=\"item\"><span class=\"head\">%s</span>"
"<div class=\"desc\">%s</div></div></div>"
"<div><h3>技能 SKILLS</h3><div class=\"skills\">%s</div></div>"
"<div><h3>证书与获奖 AWARDS</h3><div class=\"desc\">%s</div></div>"
"<div><h3>自我评价 ABOUT ME</h3><div class=\"desc\">%s</div></div>"
"</body></html>\n",
        name, theme, name, target, phone, email, site,
        school, g_r.degree, g_r.school_time,
        job, job_time, job_desc,
        proj, proj_desc, skills, awards, summary);
    fclose(f);
    printf("已导出 HTML 简历：%s\n", OUT_FILE);
    printf("用浏览器打开该文件，选择「打印 → 另存为 PDF」即可导出 PDF。\n");
    pause_return();
}

/* ==================== 主菜单 ==================== */

static void print_menu(void)
{
    static const char *names[] = { "经典基础", "专业商务", "创意突出", "极简雅致" };
    clear_screen();
    printf("========== 简历急救站（C 语言版）==========\n");
    printf("当前：%s  模板：%s  高级模板：%s\n\n",
           g_r.name[0] ? g_r.name : "（未填写）",
           names[g_r.tpl], g_r.unlocked ? "已解锁" : "未解锁");
    printf("  1. 编辑简历\n");
    printf("  2. 查看简历\n");
    printf("  3. 保存简历（%s）\n", DATA_FILE);
    printf("  4. 加载简历\n");
    printf("  5. 选择模板 / 解锁\n");
    printf("  6. 导出 HTML 简历（%s）\n", OUT_FILE);
    printf("  0. 退出\n\n");
    printf("请选择: ");
}

int main(void)
{
    char line[32];
    init_console();
    init_sample();

    printf("简历急救站已启动。已预填一份 C++ 方向的示例简历，可直接修改。\n");
    pause_return();

    for (;;) {
        print_menu();
        if (!fgets(line, sizeof(line), stdin)) break;
        switch (atoi(line)) {
            case 1: edit_resume(); break;
            case 2: show_resume(); break;
            case 3: save_resume(); break;
            case 4: load_resume(); break;
            case 5: choose_template(); break;
            case 6: export_html(); break;
            case 0: printf("已退出。\n"); return 0;
            default: printf("无效选择，请输入 0~6。\n"); pause_return(); break;
        }
    }
    return 0;
}
