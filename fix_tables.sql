CREATE TABLE IF NOT EXISTS friend (
  id int UNSIGNED NOT NULL AUTO_INCREMENT,
  self_id int NOT NULL,
  friend_id int NOT NULL,
  back varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NULL DEFAULT '',
  PRIMARY KEY (id) USING BTREE,
  UNIQUE INDEX self_friend(self_id ASC, friend_id ASC) USING BTREE
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_unicode_ci ROW_FORMAT = Dynamic;

CREATE TABLE IF NOT EXISTS friend_apply (
  id bigint NOT NULL AUTO_INCREMENT,
  from_uid int NOT NULL,
  to_uid int NOT NULL,
  status smallint NOT NULL DEFAULT 0,
  PRIMARY KEY (id) USING BTREE,
  UNIQUE INDEX from_to_uid(from_uid ASC, to_uid ASC) USING BTREE
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_unicode_ci ROW_FORMAT = Dynamic;

DROP PROCEDURE IF EXISTS reg_user;

CREATE TABLE IF NOT EXISTS ChatMessage (
    message_id INT AUTO_INCREMENT PRIMARY KEY,
    thread_id INT DEFAULT 0,
    sender_id INT NOT NULL,
    recv_id INT NOT NULL,
    unique_id VARCHAR(128) DEFAULT '',
    content TEXT,
    chat_time VARCHAR(32),
    status INT DEFAULT 0,
    msg_type INT DEFAULT 0,
    file_size BIGINT DEFAULT 0,
    file_path VARCHAR(512) DEFAULT '',
    INDEX idx_sender(sender_id),
    INDEX idx_recv(recv_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
