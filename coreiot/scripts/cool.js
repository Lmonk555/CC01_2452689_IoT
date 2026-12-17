return typeof msg.temperature === "number" && isFinite(msg.temperature) && msg.temperature < 33;
