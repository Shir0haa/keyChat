DROP PROCEDURE IF EXISTS reg_user;
delimiter //
CREATE PROCEDURE reg_user(IN new_name VARCHAR(255), IN new_email VARCHAR(255), IN new_pwd VARCHAR(255), OUT result INT)
BEGIN
    DECLARE EXIT HANDLER FOR SQLEXCEPTION
    BEGIN
        ROLLBACK;
        SET result = -1;
    END;
    START TRANSACTION;
    IF EXISTS (SELECT 1 FROM user WHERE name = new_name) THEN
        SET result = 0;
        COMMIT;
    ELSE
        IF EXISTS (SELECT 1 FROM user WHERE email = new_email) THEN
            SET result = 0;
            COMMIT;
        ELSE
            UPDATE user_id SET id = id + 1;
            SELECT id INTO @new_id FROM user_id;
            INSERT INTO user (uid, name, email, pwd, nick, `desc`, sex, icon) VALUES (@new_id, new_name, new_email, new_pwd, '', '', 0, '');
            SET result = @new_id;
            COMMIT;
        END IF;
    END IF;
END //
delimiter ;
