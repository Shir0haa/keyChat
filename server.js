const grpc = require('@grpc/grpc-js');
const message_proto = require('./proto');
const emailModule = require('./email');
const const_module = require('./const');
const config_module = require('./config')
const redis_module = require('./redis')

function generate4DigitCode() {
    return Math.floor(Math.random() * 10000).toString().padStart(4, '0');
}

async function GetVarifyCode(call, callback) {
    console.log("email is ", call.request.email)
    try{
        let redisKey = const_module.code_prefix + call.request.email;
        let query_res = await redis_module.GetRedis(redisKey);
        console.log("query_res is ", query_res)
        let uniqueId = query_res;

        // 先判空，避免 query_res 为 null 时访问 length 报错。
        const is4DigitCode = typeof uniqueId === 'string' && /^\d{4}$/.test(uniqueId);
        if(!is4DigitCode){
            uniqueId = generate4DigitCode();
            let bres = await redis_module.SetRedisExpire(redisKey, uniqueId, 180)
            if(!bres){
                callback(null, { email:  call.request.email,
                    error:const_module.Errors.RedisErr
                });
                return;
            }
        }

        console.log("uniqueId is ", uniqueId)
        console.log("uniqueId is ", uniqueId)
        let text_str =  '您的验证码为'+ uniqueId +'请三分钟内完成注册'
        //发送邮件
        let mailOptions = {
            from: config_module.email_user,
            to: call.request.email,
            subject: '验证码',
            text: text_str,
        };
    
        let send_res = await emailModule.SendMail(mailOptions);
        console.log("send res is ", send_res)

        callback(null, { email:  call.request.email,
            error:const_module.Errors.Success
        }); 
        
 
    }catch(error){
        console.log("catch error is ", error)

        callback(null, { email:  call.request.email,
            error:const_module.Errors.Exception
        }); 
    }
     
}

function main() {
    var server = new grpc.Server()
    server.addService(message_proto.VarifyService.service, { GetVarifyCode: GetVarifyCode })
    server.bindAsync('0.0.0.0:50051', grpc.ServerCredentials.createInsecure(), (err, port) => {
        if (err) {
            console.error('grpc bind failed:', err.message || err)
            return
        }
        console.log(`grpc server started on port ${port}`)
    })
}

main()