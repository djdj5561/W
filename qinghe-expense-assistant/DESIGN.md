---
name: 青禾报销助手企业版
description: 面向财务审核的清晰、克制的报销工作台
colors:
  forest: "#174b39"
  forest-hover: "#23634b"
  lime: "#cee873"
  paper: "#f3f5ef"
  sheet: "#fffefa"
  ink: "#182720"
  muted: "#68766d"
  line: "#dce2da"
  leaf: "#e6efe2"
  amber: "#875a0b"
  amber-bg: "#f6ebcd"
  red: "#9c3931"
  red-bg: "#f5e3df"
  blue: "#355b6c"
  blue-bg: "#e4edf0"
typography:
  body:
    fontFamily: '"Microsoft YaHei", "PingFang SC", "Noto Sans CJK SC", sans-serif'
    fontSize: "11px"
    fontWeight: 400
    lineHeight: 1.5
  label:
    fontFamily: '"Microsoft YaHei", "PingFang SC", "Noto Sans CJK SC", sans-serif'
    fontSize: "9px"
    fontWeight: 600
    lineHeight: 1.4
  data:
    fontFamily: '"Cascadia Mono", Consolas, monospace'
    fontSize: "11px"
    fontWeight: 600
    lineHeight: 1.4
rounded:
  xs: "4px"
  sm: "6px"
  md: "8px"
  lg: "11px"
  xl: "12px"
spacing:
  xs: "4px"
  sm: "8px"
  md: "12px"
  lg: "16px"
  xl: "22px"
components:
  button-primary:
    backgroundColor: "{colors.forest}"
    textColor: "#ffffff"
    rounded: "{rounded.sm}"
    height: "36px"
    padding: "0 13px"
  button-primary-hover:
    backgroundColor: "{colors.forest-hover}"
    textColor: "#ffffff"
    rounded: "{rounded.sm}"
    height: "36px"
    padding: "0 13px"
  button-secondary:
    backgroundColor: "{colors.sheet}"
    textColor: "{colors.ink}"
    rounded: "{rounded.sm}"
    height: "36px"
    padding: "0 13px"
  card:
    backgroundColor: "{colors.sheet}"
    textColor: "{colors.ink}"
    rounded: "{rounded.xl}"
    padding: "16px"
---

# Design System: 青禾报销助手企业版

## Overview

**Creative North Star: “安静的财务工作台”**

这个界面围绕审核任务组织信息：深森林绿标识工作区域与关键操作，浅纸色背景承托队列、指标和单据证据。整体保持紧凑、清楚、低干扰，让审核人能先扫描状态，再查看票据字段与规则依据。

桌面端以左侧导航、队列和右侧单据详情构成工作台；窄屏收起侧栏并把详情放在队列之后。页面中的指标和单据都属于演示样例，相关视觉标签应保持可见。

**Key Characteristics:**
- 用森林绿标出主要操作和当前工作区域
- 以柔和中性色承载高密度业务信息
- 用带文字的状态标签表达审核结果
- 桌面队列与单据详情并列，手机端优先保留队列

## Colors

调色以深绿和温暖的浅纸色为主，状态颜色只用于对应的审核提示。

### Primary
- **森林绿**：用于侧边栏、主要按钮、当前选择状态和关键强调。
- **嫩芽绿**：用于品牌标记和深色区域内的小面积提示。
- **叶片浅绿**：用于选中行和低风险状态底色。

### Neutral
- **纸雾底色**：全页基础背景。
- **暖白纸面**：卡片、表格和对话框的承载表面。
- **墨绿文字**：主要文字与高优先级字段。
- **灰绿辅助字**：标签、解释文字和次级信息。
- **雾灰绿分隔线**：轻量边界和表格分隔。

### Named Rules
**状态颜色规则。** 琥珀、红色和蓝色只表达待核验、退回和已处理等状态含义，并始终配合文字标签。

## Typography

**Display Font:** Microsoft YaHei（回退到 PingFang SC、Noto Sans CJK SC、sans-serif）  
**Body Font:** Microsoft YaHei（回退到 PingFang SC、Noto Sans CJK SC、sans-serif）  
**Label/Mono Font:** Cascadia Mono（回退到 Consolas、monospace）

**Character:** 中文无衬线字体保持操作界面易读；单号、金额等数据使用等宽字形，便于纵向比较。

### Hierarchy
- **Headline**（700，约 24–32px，行高 1.15）：页面标题。
- **Title**（650–730，14–18px）：队列标题、详情标题与弹窗标题。
- **Body**（400，约 10–11px，行高约 1.5）：表格信息、说明和字段内容。
- **Label**（600–700，约 8–10px）：字段名、状态说明和辅助元信息。
- **Data**（600，约 9–24px，等宽）：金额、单号和演示指标。

## Layout

桌面工作台使用约 224px 的固定侧栏，内容区上限约 1500px；审核面板以可伸缩队列配约 335px 详情栏。宽度低于约 850px 时压缩导航并堆叠详情，低于约 560px 时切换为底部导航、双列指标和更精简的表格列。面板内使用 4–22px 的紧凑间距；窄屏保留左右约 12px 边距。

## Elevation & Depth

页面主要通过纸面与背景的色调差、细分隔线和轻柔阴影区分层级。队列与详情面板仅使用柔和的环境阴影；弹窗和提示层可使用更明显的阴影以标示浮层关系。

## Shapes

控件使用轻微圆角（4–8px），卡片使用更柔和的圆角（11–12px）。票据示意保留接近纸张的直角比例和轻微旋转。边框细且低对比，状态胶囊与头像使用圆形或小圆角。

## Components

- **主要按钮：** 森林绿实底、白字，悬停时转为较亮的森林绿；用于提交、确认等主要动作。
- **次要按钮：** 暖白底与细边框；用于导出或返回等辅助动作。
- **队列表格：** 表头采用浅灰绿底，选中行用浅叶绿底并以左侧绿线定位。
- **状态标签：** 使用小面积色底、同色圆点和明确文字，不能仅凭颜色传递状态。
- **证据卡片：** 单据字段、规则检查和审计记录保持分区，便于复核依据。
- **输入控件：** 浅色表面、细边框、清晰标签；键盘焦点应有可见反馈。

## Do's and Don'ts

- Do 保持演示数据标记与页面中的示例内容同时可见。
- Do 在审核操作旁展示对应的票据字段或规则证据。
- Do 让状态含义同时通过文字和颜色表达。
- Don't 把示例指标写成真实运营承诺。
- Don't 暗示界面已连接真实 OCR、云端 API 或企业财务系统。
- Don't 用高饱和装饰色抢过审核内容的注意力。
