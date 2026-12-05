use std::{
    fs::{File, OpenOptions},
    io::{BufRead, BufReader, Write},
    os::unix::fs::OpenOptionsExt,
    path::Path,
};
/// Original 0x4144D0 resumes numbering from existing lines; 0x4146F0 appends END.
pub struct Recording {
    file: File,
    pub rows: u64,
}
impl Recording {
    pub fn open(path: &Path, english: bool) -> Result<Self, String> {
        let mut file = OpenOptions::new()
            .read(true)
            .append(true)
            .create(true)
            .mode(0o600)
            .custom_flags(libc::O_NOFOLLOW | libc::O_NONBLOCK)
            .open(path)
            .map_err(|e| e.to_string())?;
        if !file.metadata().map_err(|e| e.to_string())?.is_file() {
            return Err("Recording path must be a regular file".into());
        }
        let mut lines: u64 = 0;
        let mut reader = BufReader::new(&file);
        let mut buffer = vec![];
        loop {
            buffer.clear();
            let n = reader
                .read_until(b'\n', &mut buffer)
                .map_err(|e| e.to_string())?;
            if n == 0 {
                break;
            }
            lines += 1;
        }
        if file.metadata().map_err(|e| e.to_string())?.len() == 0 {
            let header = if english {
                "No,Pos,Gol,Ft,V,C,T,Vol,Err\r\n"
            } else {
                "序号,位置,目标,扭矩,速度,电流,温度,电压,状态\r\n"
            };
            let (bytes, _, bad) = encoding_rs::GBK.encode(header);
            if bad {
                return Err("CSV header cannot be encoded".into());
            }
            file.write_all(&bytes).map_err(|e| e.to_string())?;
        }
        Ok(Self {
            file,
            rows: lines.saturating_sub(1),
        })
    }
    pub fn append(&mut self, values: [i16; 8]) -> Result<(), String> {
        writeln!(
            self.file,
            "{},{},{},{},{},{},{},{},{},END\r",
            self.rows,
            values[0],
            values[1],
            values[2],
            values[3],
            values[4],
            values[5],
            values[6],
            values[7]
        )
        .map_err(|e| e.to_string())?;
        self.file.flush().map_err(|e| e.to_string())?;
        self.rows += 1;
        Ok(())
    }
}
#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn append_resume_and_gbk_header() {
        let path = std::env::temp_dir().join(format!("fd-recording-{}.csv", std::process::id()));
        let _ = std::fs::remove_file(&path);
        {
            let mut r = Recording::open(&path, false).unwrap();
            r.append([-1, 2, 3, 4, 5, 6, 120, 32]).unwrap();
        }
        {
            let mut r = Recording::open(&path, false).unwrap();
            assert_eq!(r.rows, 1);
            r.append([0; 8]).unwrap();
        }
        let bytes = std::fs::read(&path).unwrap();
        let (text, _, _) = encoding_rs::GBK.decode(&bytes);
        assert!(text.contains("0,-1,2,3,4,5,6,120,32,END\r\n1,0,0,0,0,0,0,0,0,END\r\n"));
        std::fs::remove_file(path).unwrap();
    }
}
