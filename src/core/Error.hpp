#pragma once

namespace memd {

enum class FileError {
    FileIoError,
    FileOpenError,
};

enum class NetError {
    InvalidAddress,
    SocketCreateFailed,
    SocketOptionFailed,
    SetNonblockingFailed,
    BindFailed,
    ListenFailed,
    AcceptFailed,
    ReceiveFailed,
    SendFailed,
    TimerCreateFailed,
    TimerSetFailed,
    EventFdCreateFailed,
    EpollCreateFailed,
    EpollCtlFailed,
    EpollWaitFailed,
};

} // namespace memd
