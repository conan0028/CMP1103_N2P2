```mermaid
flowchart LR
    subgraph TX["Dispositivo 1 - Transmissor (C/C++)"]
        direction TB
        S1["audiotestsrc<br/>(test: 440 Hz)"]
        S2["autoaudiosrc<br/>(mic)"]
        S3["uridecodebin<br/>(arquivo/URI)"]

        AC["audioconvert"]
        AR["audioresample"]
        CF["capsfilter<br/>S16BE / 44100Hz / 2ch"]
        PAY["rtpL16pay<br/>pt=96"]
        USINK["udpsink<br/>host=IP_RECEPTOR<br/>port=5000"]

        S1 --> AC
        S2 --> AC
        S3 -->|audio/x-raw| AC
        AC --> AR --> CF --> PAY --> USINK

        subgraph PREV["Preview Local (opcional)"]
            VQ["queue"] --> VC["videoconvert"] --> VB["videobalance<br/>saturation=0.0"] --> VS["autovideosink"]
        end
        S3 -.->|video/x-raw| VQ
    end

    NET(("Rede Local / Hotspot<br/>RTP sobre UDP<br/>Porta 5000"))

    subgraph RX["Dispositivo 2 - Receptor (C/C++)"]
        direction TB
        USRC["udpsrc<br/>port=5000<br/>caps=application/x-rtp, L16, PT=96"]
        JB["rtpjitterbuffer<br/>latency=X ms<br/>do-lost=true<br/>post-drop-messages=true"]
        DEPAY["rtpL16depay"]
        RQ["queue"]
        RAC["audioconvert"]
        RAR["audioresample"]
        ASINK["autoaudiosink"]

        USRC --> JB --> DEPAY --> RQ --> RAC --> RAR --> ASINK

        JB -.->|"post-drop-messages"| DROP["Mensagem DROP<br/>(bus_call)"]
        JB -.->|"g_object_get stats"| STATS["Leitura STATS<br/>(timer 2s)"]
        JB -.->|"GstRTPPacketLost"| LOSS["Evento LOSS<br/>(pad probe no depay)"]
    end

    USINK -->|Fluxo RTP/UDP| NET -->|Fluxo RTP/UDP| USRC
```