"""Append-only GBK recording with the original row numbering and END field."""
from pathlib import Path


class Recording:
    def __init__(self, file, rows):
        self.file,self.rows = file,rows

    @classmethod
    def open(cls, path, english):
        file = Path(path).open('a+b')
        try:
            file.seek(0)
            lines = sum(1 for _ in file)
            file.seek(0,2)
            if file.tell() == 0:
                header = 'No,Pos,Gol,Ft,V,C,T,Vol,Err\r\n' if english else '序号,位置,目标,扭矩,速度,电流,温度,电压,状态\r\n'
                file.write(header.encode('gbk'))
                file.flush()
            return cls(file,max(0,lines-1))
        except Exception:
            file.close()
            raise

    def append(self, values):
        if len(values) != 8 or any(not isinstance(v,int) or not -32768 <= v <= 32767 for v in values):
            raise ValueError('Recording requires eight signed 16-bit values')
        row = ','.join(map(str,[self.rows,*values])) + ',END\r\n'
        self.file.write(row.encode('ascii'))
        self.file.flush()
        self.rows += 1

    def close(self):
        self.file.close()

    def __enter__(self):
        return self

    def __exit__(self, *exc):
        self.close()
