# Mini Project: Ranking System

โปรเจกต์นี้ให้น้อง ๆ ลองสร้างระบบจัดอันดับทีมจากผลการแข่งขัน โดยใช้ภาษา C

ในไฟล์ `template.c` จะมีโครงสร้างข้อมูล การอ่านไฟล์ และการพิมพ์ตารางให้แล้ว หน้าที่ของน้อง ๆ คือเติม logic สำคัญของระบบ ranking ให้สมบูรณ์

## เป้าหมายของกิจกรรม

หลังทำโปรเจกต์นี้ น้องควรอธิบายได้ว่า:

- ใช้ `struct` เพื่อเก็บข้อมูลทีมอย่างไร
- ใช้ array เก็บหลายทีมอย่างไร
- ทำไมต้องมีตัวแปร `teamCount`
- อ่านข้อมูลจากไฟล์แล้วนำมาเก็บใน array ได้อย่างไร
- ค้นหาทีมจากชื่อได้อย่างไร
- update คะแนน ชนะ แพ้ เสมอ และ goal difference หลังแข่งได้อย่างไร
- เพิ่ม ลบ และเรียงลำดับข้อมูลใน array ได้อย่างไร
- handle edge case เพื่อไม่ให้โปรแกรมทำงานผิดได้อย่างไร

## Input File Format

ไฟล์ `input.txt` เป็นข้อมูลแบบ comma-separated คล้าย CSV

```txt
teamName,points,wins,loses,draws,GD
```

ตัวอย่าง:

```txt
Thailand,1200.00,0,0,0,0
Japan,1850.50,0,0,0,0
Brazil,2100.75,0,0,0,0
```

ความหมายของแต่ละ field:

- `teamName`: ชื่อทีม
- `points`: คะแนน ranking ปัจจุบัน
- `wins`: จำนวนครั้งที่ชนะ
- `loses`: จำนวนครั้งที่แพ้
- `draws`: จำนวนครั้งที่เสมอ
- `GD`: goal difference รวม

## Goal Difference

Goal difference หรือ `GD` คือผลต่างระหว่างจำนวนประตูที่ยิงได้กับจำนวนประตูที่เสีย

สำหรับการแข่งขันหนึ่งนัด:

```txt
matchGD = goalTeam1 - goalTeam2
```

ตัวอย่าง:

```txt
Thailand Japan 2 0
```

จะได้:

```txt
matchGD = 2 - 0 = 2
```

ดังนั้น:

- Thailand ได้ `goaldiff += 2`
- Japan ได้ `goaldiff -= 2`

ถ้าเป็น:

```txt
Thailand Japan 1 3
```

จะได้:

```txt
matchGD = 1 - 3 = -2
```

ดังนั้น:

- Thailand ได้ `goaldiff += -2`
- Japan ได้ `goaldiff -= -2` ซึ่งเท่ากับ `+2`

## Point Calculation

ระบบนี้ไม่ได้ใช้คะแนนแบบฟุตบอลทั่วไปที่ชนะได้ 3 แต้ม แต่ใช้สูตร ranking point

สูตร:

```txt
updateScore = 1.0 + (pointsDiff * 0.01) + (goalDiff * 0.5)
```

โดย:

```txt
pointsDiff = absolute value ของ points ทีมที่ 1 - points ทีมที่ 2
goalDiff = absolute value ของ goal ทีมที่ 1 - goal ทีมที่ 2
```

ตัวอย่าง:

```txt
Thailand points = 1200.00
Japan points = 1850.50
Result: Thailand Japan 2 1
```

คิดทีละขั้น:

```txt
pointsDiff = |1200.00 - 1850.50| = 650.50
goalDiff = |2 - 1| = 1

updateScore = 1.0 + (650.50 * 0.01) + (1 * 0.5)
updateScore = 1.0 + 6.505 + 0.5
updateScore = 8.005
```

ถ้า Thailand ชนะ:

- Thailand points เพิ่ม `8.005`
- Japan points ลด `8.005`

ถ้า Japan ชนะ:

- Japan points เพิ่ม `8.005`
- Thailand points ลด `8.005`

ถ้าเสมอ:

- เพิ่ม `draw` ให้ทั้งสองทีม
- ไม่ต้องเพิ่มหรือลด points

## Core Tasks

### 1. Find Team

เขียน function สำหรับค้นหาทีมจากชื่อ

สิ่งที่ต้องทำ:

- loop ตั้งแต่ index `0` ถึง `teamCount - 1`
- เปรียบเทียบชื่อทีมใน array กับชื่อที่ต้องการหา
- ถ้าเจอ ให้ return index
- ถ้าไม่เจอ ให้ return `-1`

คำถามที่ต้องอธิบายได้:

- ทำไมต้อง return index?
- ทำไมถ้าไม่เจอต้อง return `-1`?
- ใช้ `strcmp` เพื่อเปรียบเทียบ string อย่างไร?

### 2. Update Table

เขียน function สำหรับรับผลการแข่งขันแล้ว update ตาราง ranking

สิ่งที่ต้องทำ:

- เช็คว่าทีมสองทีมไม่ใช่ทีมเดียวกัน
- เช็คว่าจำนวนประตูไม่ติดลบ
- หา index ของทั้งสองทีม
- คำนวณ `matchGD`
- คำนวณ `updateScore`
- update `win`, `lose`, `draw`, `points`, และ `goaldiff`

คำถามที่ต้องอธิบายได้:

- ถ้า `matchGD > 0` หมายความว่าใครชนะ?
- ถ้า `matchGD < 0` หมายความว่าใครชนะ?
- ถ้า `matchGD == 0` ต้อง update อะไร?
- ทำไมทีมแพ้ต้องโดนลบ points?
- ทำไม goal difference ของสองทีมถึงเป็นค่าตรงข้ามกัน?

### 3. Add New Team

เขียน function สำหรับเพิ่มทีมใหม่เข้าไปในตาราง

สิ่งที่ต้องทำ:

- เช็คว่าจำนวนทีมยังไม่เกิน `MAX_TEAMS`
- copy ชื่อทีมเข้า array
- set points ตาม input
- set `win`, `lose`, `draw`, `goaldiff` เป็น `0`
- เพิ่ม `teamCount`
- return `teamCount` ใหม่

คำถามที่ต้องอธิบายได้:

- ทำไม function นี้ต้อง return `teamCount`?
- ถ้าไม่เพิ่ม `teamCount` จะเกิดอะไรขึ้น?
- ทำไมต้องเช็ค `MAX_TEAMS` ก่อนเพิ่มทีม?

## Challenge Tasks

### 4. Delete Team

เขียน function สำหรับลบทีมออกจาก array

สิ่งที่ต้องทำ:

- หา index ของทีมที่จะลบ
- ถ้าไม่เจอ ให้ return `teamCount` เดิม
- shift ข้อมูลหลัง index นั้นไปทางซ้ายหนึ่งช่อง
- ลด `teamCount`
- return `teamCount` ใหม่

ตัวอย่าง:

```txt
Before:
0 Thailand
1 Japan
2 Brazil

Delete Japan

After:
0 Thailand
1 Brazil
```

คำถามที่ต้องอธิบายได้:

- ทำไมต้อง shift array?
- ถ้าลบทีมสุดท้าย ต้อง shift กี่ครั้ง?
- ถ้าลบทีมที่ไม่มีอยู่ ควรทำอย่างไร?

### 5. Sort Teams

เขียน function สำหรับเรียงอันดับทีม

กติกาการเรียง:

1. points มากกว่า อยู่ก่อน
2. ถ้า points เท่ากัน ให้ดู goal difference มากกว่า
3. ถ้า points และ goal difference เท่ากัน ให้เรียงชื่อทีมตามตัวอักษร

ตัวอย่าง:

```txt
Brazil,2100.75,0,0,0,0
France,2015.00,0,0,0,0
Germany,1980.25,0,0,0,0
```

คำถามที่ต้องอธิบายได้:

- ใช้ loop ซ้อนกันเพื่อ sort อย่างไร?
- เงื่อนไขไหนที่ทำให้ต้อง swap?
- ทำไมต้องมี tie-break?
- ใช้ `strcmp` ในการเรียงชื่ออย่างไร?

## Edge Cases ที่ควร Handle

โปรแกรมที่ดีไม่ควรทำงานได้แค่ input ปกติ แต่ควรรับมือ case แปลก ๆ ได้ด้วย

### Match Result Edge Cases

- ใส่ชื่อทีมเดียวกันทั้งสองฝั่ง
- ใส่ประตูติดลบ
- ใส่ชื่อทีมที่ไม่มีอยู่ในตาราง
- แข่งเสมอ
- ทีมอันดับต่ำชนะทีมอันดับสูง
- ยิงห่างหลายประตู

### Add Team Edge Cases

- ตารางเต็มแล้ว
- เพิ่มทีมชื่อซ้ำ
- points ติดลบ
- ชื่อทีมยาวเกินขนาด array

### Delete Team Edge Cases

- ลบทีมที่ไม่มีอยู่
- ลบทีมแรก
- ลบทีมกลาง array
- ลบทีมสุดท้าย
- ลบตอน `teamCount` เป็น 0

### Sort Edge Cases

- points เท่ากัน
- points และ goal difference เท่ากัน
- มีทีมเดียว
- ไม่มีทีมเลย
- มีหลายทีมที่ต้องเรียงตามชื่อ

## Suggested Test Cases

### Read and Print

Input:

```txt
1
2
-1
```

Expected behavior:

- อ่านข้อมูลจาก `input.txt`
- แสดงตาราง ranking ได้ครบทุก column
- จบโปรแกรมได้

### Update: Team 1 Wins

Input:

```txt
1
3
Thailand Japan 2 1
2
-1
```

Expected behavior:

- Thailand wins เพิ่ม 1
- Japan loses เพิ่ม 1
- Thailand GD เพิ่ม 1
- Japan GD ลด 1
- Thailand points เพิ่มตามสูตร
- Japan points ลดตามสูตร

### Update: Draw

Input:

```txt
1
3
Thailand Japan 1 1
2
-1
```

Expected behavior:

- Thailand draws เพิ่ม 1
- Japan draws เพิ่ม 1
- points ไม่เปลี่ยน
- GD ไม่เปลี่ยน

### Invalid Match

Input:

```txt
1
3
Thailand Thailand 1 0
3
Thailand Japan -1 0
3
Thailand Korea 1 0
-1
```

Expected behavior:

- โปรแกรมไม่ crash
- ไม่ update ตารางเมื่อ input ไม่ถูกต้อง
- แสดง error message ที่เข้าใจได้

## Submission Requirement

น้องต้องส่ง:

- ไฟล์ `.c` ที่ compile และ run ได้
- screenshot หรือ output ตัวอย่างหลัง run test
- คำอธิบาย logic สั้น ๆ ของ function ที่เขียน
- รายชื่อ edge cases ที่ตัวเอง handle แล้ว

## Explanation Checklist

ตอนนำเสนอหรือ demo น้องควรตอบได้ว่า:

- ข้อมูลทีมหนึ่งทีมถูกเก็บไว้ที่ไหน?
- ข้อมูลหลายทีมถูกเก็บอย่างไร?
- `teamCount` มีหน้าที่อะไร?
- `readTable` อ่านข้อมูล format ไหน?
- update score คำนวณอย่างไร?
- goal difference คิดอย่างไร?
- ถ้า input ผิด โปรแกรมป้องกันอย่างไร?
- challenge function ที่ทำ ใช้ algorithm อะไร?
