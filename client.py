import win32pipe, win32file

pipe_path = r'\\.\pipe\FileScopePipe'

pipe = win32file.CreateFile(
    pipe_path, 
    win32file.GENERIC_READ | win32file.GENERIC_WRITE, 
    0, None, win32file.OPEN_EXISTING, 0, None
)

file_path = b'C:\\Windows\\System32\\notepad.exe'
win32file.WriteFile(pipe, file_path)

_, data = win32file.ReadFile(pipe, 4096)
print(data.decode('utf-8'))