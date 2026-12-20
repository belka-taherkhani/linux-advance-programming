# UML class diagram

Teal classes belong to part A (filesystem and the commands pwd, cd, file, ls).
Orange classes belong to part B (shell, command interface, mv, nano, exit).

```mermaid
classDiagram
    class Node {
        <<abstract>>
        -Directory parent\_
        +isDirectory() bool\*
        +size() int\*
        +getParent() Directory
        +setParent(Directory)
    }
    class File {
        -string content\_
        +isDirectory() bool
        +size() int
        +getContent() string
        +setContent(string)
        +append(string)
    }
    class Directory {
        -map children\_
        +isDirectory() bool
        +size() int
        +addChild(string, Node)
        +getChild(string) Node
        +removeChild(string) Node
        +getChildren() map
        +nameOf(Node) string
    }
    class FileSystem {
        -Directory root\_
        -Directory current\_
        +resolve(string, PathError) Node
        +pathOf(Node) string
        +getRoot() Directory
        +getCurrent() Directory
        +setCurrent(Directory)
    }
    class PathError {
        <<enumeration>>
        PATH\_OK
        PATH\_NOT\_FOUND
        PATH\_NOT\_A\_DIRECTORY
    }
    class PwdCommand
    class CdCommand
    class FileCommand {
        -typeOf(Node) string
        -endsWith(string, string) bool
    }
    class LsCommand {
        -splitArgs()
        -listDirectory()
        -printEntry()
    }

    class Shell {
        -map commands\_
    }
    class Command {
        <<abstract>>
        +execute(Context, args, in, out)\*
    }
    class Context {
        -FileSystem fs\_
        -Directory home\_
        +getFileSystem() FileSystem
        +getHome() Directory
        +getCurrent() Directory
        +setCurrent(Directory)
        +getCurrentPath() string
    }
    class ShellError {
        <<exception>>
    }
    class MvCommand
    class NanoCommand
    class ExitCommand

    Node <|-- File
    Node <|-- Directory
    Directory "1" \*-- "0..\*" Node : children\_
    FileSystem "1" \*-- "1" Directory : root\_
    FileSystem --> Directory : current\_
    FileSystem ..> PathError
    Context --> FileSystem
    Context --> Directory : home\_

    Shell "1" \*-- "0..\*" Command : commands\_
    Shell ..> Context : creates
    Shell ..> ShellError : catches

    Command <|-- PwdCommand
    Command <|-- CdCommand
    Command <|-- FileCommand
    Command <|-- LsCommand
    Command <|-- MvCommand
    Command <|-- NanoCommand
    Command <|-- ExitCommand

    PwdCommand ..> Context
    CdCommand ..> Context
    FileCommand ..> Context
    LsCommand ..> Context
    MvCommand ..> Context
    NanoCommand ..> Context
    ExitCommand ..> Context

    PwdCommand ..> ShellError
    CdCommand ..> ShellError
    FileCommand ..> ShellError
    LsCommand ..> ShellError
    MvCommand ..> ShellError
    NanoCommand ..> ShellError
    ExitCommand ..> ShellError

    classDef partA fill:#d5f0e8,stroke:#0f6e56,color:#04342c
    classDef partB fill:#fbe3d4,stroke:#993c1d,color:#4a1b0c
    class Node,File,Directory,FileSystem,PathError,PwdCommand,CdCommand,FileCommand,LsCommand partA
    class Shell,Command,Context,ShellError,MvCommand,NanoCommand,ExitCommand partB
