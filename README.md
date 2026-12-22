# Text Editor

![Architecture](docs/architecture.png)

## تشغيل نسخة التكامل

الفرع ده فيه سيرفر C++17 بيدعم 14 مسار وقائمة مزدوجة وسجل تراجع وإعادة وتحليل نص. المكتبات موجودة في backend/vendor. استخدم CMake ومترجم 64 بت. على Windows 10 أو أحدث مع Visual Studio Build Tools تقدر تشغل run-windows.bat. للتجربة والاختبارات من جذر المشروع استخدم

```sh
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

شغّل `./build/server` على Linux أو `.\build\Debug\server.exe` مع Visual Studio. جرّب http://127.0.0.1:8080/api/health . اختبار API التلقائي محتاج Python 3.9 أو أحدث وبيشغّل سيرفر منفصل في مجلد مؤقت.

في تيرمنال تاني شغّل الواجهة باستخدام Node.js 22.12 أو أحدث من جذر المشروع

```sh
cd frontend/editor-ui
npm ci
npm run dev
```

Vite بيوجه /api للسيرفر المحلي. شغّل السيرفر والواجهة في نفس الوقت وافتح العنوان المحلي اللي طبعه Vite. جرّب مستند جديد واكتب نص، بعدها جرّب البحث والاستبدال والتراجع واحفظ من أيقونة القرص. استخدم اسم إنجليزي بسيط زي notes.txt. لفتح الملف اضغط أيقونة المجلد. أيقونة الرسم البياني بتعرض تكرار الكلمات. اختصار Ctrl+S بيحفظ على السيرفر وقت الاتصال وبيحمّل نسخة محلية عند انقطاعه. اختبر فرق النصوص من مجلد الواجهة بأمر `node tests/sync.mjs`.

حالة Synced معناها إن النص وصل للذاكرة. حفظ الملف على القرص خطوة منفصلة. السيرفر بيستقبل نص عادي، وتنسيق الخطوط والألوان محفوظ في مسودة المتصفح. التراجع على السيرفر خاص بتغييرات النص. لو اختلفت المسودة عن السيرفر تقدر تختار النسخة، أو ترفض الخيارين وتفضل محلي. استخدم تبويب واحد. نسخة GitHub Pages الثابتة بتشتغل محليًا في المتصفح من غير سيرفر C++.

السيرفر مخصص لمستخدم محلي ومستند واحد. حد النص 1 MiB. مجلد الحفظ backend/documents محتاج نظام ملفات يدعم hard links زي NTFS. السجل والتعديلات غير المحفوظة في الذاكرة فقط.

[شرح هياكل البيانات](docs/Discussion-AR.md) · [دليل API](docs/Text-Editor-API.md) · [Postman](docs/Text-Editor.postman_collection.json)

## شرح الكود بالعربي

الأدلة بتطابق [نسخة الكود 1d7a366](https://github.com/eya805/TextEditor/tree/1d7a3665b44717fe8e31bd9bba66f4ffe46f779a). اختار اسم الملف من فهرس الصفحة التانية، واضغط على شريط مسار الملف للوصول إلى المصدر على GitHub.

- [أحمد · القائمة المزدوجة واختبار التعديلات](docs/team/01-Ahmed.pdf)
- [محمود · المكدسان والتراجع والإعادة](docs/team/02-Mahmoud.pdf)
- [زياد · البحث والإحصاءات وجدول التكرار](docs/team/03-Ziad.pdf)
- [حازم · السيرفر والملفات واختبارات الربط](docs/team/04-Hazem.pdf)
- [إسلام · الواجهة والمزامنة وإعدادات التشغيل](docs/team/05-Islam.pdf)

<details>
<summary>خطة الفريق الأصلية عند بداية المشروع</summary>

## أول يوم

| الفرع | المكان | أول تسليم |
|---|---|---|
| islam | frontend/src | شغّل الواجهة وجرب زر الاتصال مع حازم. بعد كده نفذ تحميل النص وإضافة حرف |
| hazem | backend/server | شغّل health ووصّل React. بعد كده أنشئ حالة مستند واحدة ونفّذ text وinsert مع أحمد |
| ahmed | backend/core/text | نفّذ insert وgetText وremove، وبعدهم getLength وclear وتحرير الذاكرة |
| mahmoud | backend/core/history | نفّذ Stack في الهيدر ثم History وجرّب الانتقال بين المكدسين |
| ziad | backend/core/analysis | ابدأ بالبحث ثم الاستبدال والعدّ وجدول التكرار |

كل واحد يعدّل فولدره واختباره فقط في البداية. لو محتاج تغيّر توقيع دالة اتفق مع حازم الأول. خزنوا النص في القائمة. محمود يرجّع بيانات العملية وحازم يطبّقها، وزياد يستلم النص ويرجع النتائج. مواضع المؤشر بوحدات UTF-16 والملفات بترميز UTF-8.

## رفع المستودع لأول مرة — حازم فقط

فكّ الضغط واعمل Open Folder لفولدر TextEditor بالكامل بما فيه مجلد .git المخفي. أنشئ مستودع GitHub فاضي من غير README وادعُ أعضاء الفريق بصلاحية كتابة. استبدل REPO_URL بعنوانه الحقيقي. نفّذ من جذر المشروع.

```sh
git branch
git remote add origin REPO_URL
git push -u origin main
git push -u origin islam hazem ziad mahmoud ahmed
git switch hazem
```

## كل عضو بعد الرفع

اعمل clone مرة واحدة فقط، واستبدل islam باسم فرعك. الفروع موجودة بالفعل على الريموت بعد رفع حازم.

```sh
git clone REPO_URL TextEditor
cd TextEditor
git switch islam
git branch --show-current
```

بعد تعديل ملفاتك راجع التغييرات. مثال إسلام من جذر المشروع.

```sh
git status
git add frontend
git commit -m "Connect editor to health endpoint"
git push -u origin islam
```

افتح Pull Request من فرعك إلى main. حازم يراجع الربط قبل الدمج. احتفظوا بالفروع. قبل الجولة التالية احفظ تغييراتك ثم نفّذ على فرعك:

```sh
git fetch origin
git merge origin/main
```

## التشغيل

**حازم** جهّز مترجم C++17 وCMake وحط الملفين المذكورين في [تعليمات المكتبات](backend/vendor/README.md) قبل إعداد البناء. الأوامر التالية من جذر المشروع باستخدام مولّد أحادي الإعداد. على Windows مع Visual Studio استخدم build/Debug/server.exe بعد البناء.

```sh
cmake -S . -B build
cmake --build build --target server
./build/server
```

جرّب http://127.0.0.1:8080/api/health والمفروض تلاقي success بقيمة true. اشتغل من جذر المشروع عشان مجلد backend/documents يبقى ثابت.

**إسلام** استخدم Node.js 22.12 أو أحدث متوافق مع Vite 7، واحتفظ بملف package-lock.json بعد التثبيت. افتح العنوان اللي هيظهر في التيرمنال. إعدادات Vite بتوجّه /api للسيرفر المحلي.

```sh
cd frontend
npm install
npm run dev
```

لو كل واحد على جهاز مختلف، شغّل نسختك من السيرفر على نفس جهاز الواجهة بعد دمج تغييرات حازم، أو مؤقتًا جرّب بأمثلة الردود الموجودة في التوثيق.

**أحمد ومحمود وزياد** شغّلوا الاختبارات بعد تنفيذ الدوال المستخدمة. الملفات دلوقتي تعريفات أولية، فمتوقع خطأ ربط قبل التنفيذ. كل واحد يقدر يشتغل بمترجم C++ فقط من جذر المشروع بدون مكتبات السيرفر.

```sh
g++ -std=c++17 backend/tests/ahmed.cpp backend/core/text/LinkedList.cpp -o ahmed.exe
./ahmed.exe

g++ -std=c++17 backend/tests/mahmoud.cpp backend/core/history/History.cpp -o mahmoud.exe
./mahmoud.exe

g++ -std=c++17 backend/tests/ziad.cpp backend/core/analysis/TextUtils.cpp backend/core/analysis/HashTable.cpp -o ziad.exe
./ziad.exe
```

## ترتيب الدمج المقترح

1. اتصال React بالسيرفر. اعتمدوا أسماء الدوال والحقول من التوثيق.
2. دمج القائمة وتجربة إدخال نص وقراءته وحذفه من الواجهة.
3. دمج السجل ثم البحث والاستبدال والإحصائيات. اختبروا التراجع عن استبدال الكل بخطوة واحدة.
4. حفظ ملف وفتحه في مستند جديد، ثم تجربة مجموعة Postman كاملة على مجلد تجريبي.

[تفاصيل الأدوار](docs/Text-Editor-Team.pdf) · [عقد الطلبات والردود](docs/Text-Editor-API.md) · [OpenAPI](docs/Text-Editor.openapi.yaml) · [Postman](docs/Text-Editor.postman_collection.json)

</details>
